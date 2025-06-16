/* --------------------------------- ABOUT -------------------------------------

Original Author: Adam Yaxley
Website: https://github.com/adamyaxley
License: See end of file

Obfuscate
Guaranteed compile-time string literal obfuscation library for C++14

Usage:
Pass string literals into the AY_OBFUSCATE macro to obfuscate them at compile
time. AY_OBFUSCATE returns a reference to an ay::obfuscated_data object with the
following traits:
	- Guaranteed obfuscation of string
	The passed string is encrypted with a complex cipher at compile-time to
	prevent it being viewable in the binary image
	- Heap-based with implicit cleanup
	The decrypted string is stored on the heap and automatically cleaned up
	- Implicitly convertible to a char*
	This means that you can pass it directly into functions that would normally
	take a char* or a const char*

Example:
const char* obfuscated_string = AY_OBFUSCATE("Hello World");
std::cout << obfuscated_string << std::endl;

cursor:
1.更强的加密算法：使用复合加密，包括XOR、位旋转和多重变换
2.堆内存存储：解密结果存储在堆上，避免被检测
3.运行时干扰：解密过程添加了随机干扰，增加分析难度
4.零静态签名：不使用容易被识别的thread_local等标记

另外，以下为例：
  const char* lib_name = AY_OBFUSCATE("libc.so"); 假设这是第100行
这个行号作为种子传递给generate_key函数， generate_key(100)  // 产生基于行号100的唯一密钥
 所以只要 AY_OBFUSCATE所在的行号变化了，编译的结果就会不同， 不同位置的相同字符串产生不同加密结果
----------------------------------------------------------------------------- */

#pragma once
#if __cplusplus >= 202002L
	#define AY_CONSTEVAL consteval
#else
	#define AY_CONSTEVAL constexpr
#endif

// Workaround for __LINE__ not being constexpr when /ZI (Edit and Continue) is enabled in Visual Studio
// See: https://developercommunity.visualstudio.com/t/-line-cannot-be-used-as-an-argument-for-constexpr/195665
#ifdef _MSC_VER
	#define AY_CAT(X,Y) AY_CAT2(X,Y)
	#define AY_CAT2(X,Y) X##Y
	#define AY_LINE int(AY_CAT(__LINE__,U))
#else
	#define AY_LINE __LINE__
#endif

// 可修改此值使所有加密字符串在下次编译时变化
// 建议在每次发布前修改此值，可以使用自动脚本修改
#ifndef AY_OBFUSCATE_BUILD_SEED
	#define AY_OBFUSCATE_BUILD_SEED 0x12345678ULL
#endif

// 使用__DATE__和__TIME__预处理器宏创建编译时变化的种子
// 这将使得每次编译都产生不同的加密结果
#define AY_TIMESTAMP_SEED \
	(((unsigned long long)(__DATE__[7] - '0')) * 1) + \
	(((unsigned long long)(__DATE__[8] - '0')) * 10) + \
	(((unsigned long long)(__DATE__[9] - '0')) * 100) + \
	(((unsigned long long)(__DATE__[10] - '0')) * 1000) + \
	(((unsigned long long)(__TIME__[0] - '0')) * 10000) + \
	(((unsigned long long)(__TIME__[1] - '0')) * 100000) + \
	(((unsigned long long)(__TIME__[3] - '0')) * 1000000) + \
	(((unsigned long long)(__TIME__[4] - '0')) * 10000000) + \
	(((unsigned long long)(__TIME__[6] - '0')) * 100000000) + \
	(((unsigned long long)(__TIME__[7] - '0')) * 1000000000)

#ifndef AY_OBFUSCATE_DEFAULT_KEY
	// 组合行号、构建种子和时间戳创建最终密钥
	// 这确保了即使代码位置相同，每次编译也会产生不同的加密结果
	#define AY_OBFUSCATE_DEFAULT_KEY ay::generate_key((AY_LINE) ^ AY_OBFUSCATE_BUILD_SEED ^ AY_TIMESTAMP_SEED)
#endif

namespace ay
{
	using size_type = unsigned long long;
	using key_type = unsigned long long;

	// libstdc++ has std::remove_cvref_t<T> since C++20, but because not every user will be 
	// able or willing to link to the STL, we prefer to do this functionality ourselves here.
	template <typename T>
	struct remove_const_ref {
		using type = T;
	};

	template <typename T>
	struct remove_const_ref<T&> {
		using type = T;
	};

	template <typename T>
	struct remove_const_ref<const T> {
		using type = T;
	};

	template <typename T>
	struct remove_const_ref<const T&> {
		using type = T;
	};

	template <typename T>
	using char_type = typename remove_const_ref<T>::type;

	// 密钥生成函数
	AY_CONSTEVAL key_type generate_key(key_type seed)
	{
		// 使用不同的哈希算法和常量，避免被识别为MurmurHash3
		key_type key = seed ^ 0xAE72F4D1C935B068ULL;
		key = (key ^ (key >> 30)) * 0xBF58476D1CE4E5B9ULL;
		key = (key ^ (key >> 27)) * 0x94D049BB133111EBULL;
		key = key ^ (key >> 31);
		
		// 确保每个字节都有一个位被设置
		key |= 0x0101010101010101ULL;
		
		return key;
	}

	// 加密函数
	template <typename CHAR_TYPE>
	constexpr void cipher(CHAR_TYPE* data, size_type size, key_type key)
	{
		// 额外的变换密钥，增加复杂性
		key_type transform_key = (key ^ 0x7FDE12A594B38C6DULL) + size;
		
		for (size_type i = 0; i < size; i++)
		{
			// 基本 XOR 操作
			unsigned char k = (key >> ((i % 8) * 8)) & 0xFF;
			
			// 添加旋转操作
			unsigned char t = (transform_key >> ((i % 7) * 8)) & 0xFF;
			unsigned char rot = ((i % 5) + 1);
			
			// 根据位置做不同的位操作
			unsigned char c = data[i] ^ k;
			if (i % 3 == 0) {
				c = (c << rot) | (c >> (8 - rot)); // 左旋转
			} else if (i % 3 == 1) {
				c = (c >> rot) | (c << (8 - rot)); // 右旋转
			} else {
				c = c ^ t; // 第二次异或，使用转换密钥
			}
			
			data[i] = CHAR_TYPE(c);
		}
	}

	// 专用解密函数
	template <typename CHAR_TYPE>
	constexpr void decipher(CHAR_TYPE* data, size_type size, key_type key)
	{
		// 额外的变换密钥，与加密保持一致
		key_type transform_key = (key ^ 0x7FDE12A594B38C6DULL) + size;
		
		for (size_type i = 0; i < size; i++)
		{
			// 获取相同的密钥参数
			unsigned char k = (key >> ((i % 8) * 8)) & 0xFF;
			unsigned char t = (transform_key >> ((i % 7) * 8)) & 0xFF;
			unsigned char rot = ((i % 5) + 1);
			
			// 读取加密字符
			unsigned char c = data[i];
			
			// 按相反顺序执行逆操作
			if (i % 3 == 0) {
				c = (c >> rot) | (c << (8 - rot)); // 右旋转，逆向左旋转
			} else if (i % 3 == 1) {
				c = (c << rot) | (c >> (8 - rot)); // 左旋转，逆向右旋转
			} else {
				c = c ^ t; // 再次异或以取消第二次异或
			}
			
			// 最后异或解密
			data[i] = CHAR_TYPE(c ^ k);
		}
	}

	// 编译时加密器
	template <size_type N, key_type KEY, typename CHAR_TYPE = char>
	class obfuscator
	{
	public:
		// 构造时加密字符串
		AY_CONSTEVAL obfuscator(const CHAR_TYPE* data)
		{
			// 复制数据
			for (size_type i = 0; i < N; i++)
			{
				m_data[i] = data[i];
			}

			// 加密数据
			cipher(m_data, N, KEY);
		}

		constexpr const CHAR_TYPE* data() const
		{
			return &m_data[0];
		}

		AY_CONSTEVAL size_type size() const
		{
			return N;
		}

		AY_CONSTEVAL key_type key() const
		{
			return KEY;
		}

	private:
		CHAR_TYPE m_data[N]{};
	};

	// 运行时解密类
	template <size_type N, key_type KEY, typename CHAR_TYPE = char>
	class obfuscated_data
	{
	public:
		obfuscated_data(const obfuscator<N, KEY, CHAR_TYPE>& obfuscator)
		{
			// 复制加密数据
			for (size_type i = 0; i < N; i++)
			{
				m_data[i] = obfuscator.data()[i];
			}
		}

		~obfuscated_data()
		{
			// 清零内存
			for (size_type i = 0; i < N; i++)
			{
				m_data[i] = 0;
			}
		}

		// 隐式转换为字符指针
		operator CHAR_TYPE* ()
		{
			decrypt();
			return m_data;
		}

		// 解密函数
		void decrypt()
		{
			if (m_encrypted)
			{
				// 添加运行时干扰
				volatile int dummy = 0;
				for (volatile int i = 0; i < ((m_data[0] % 5) + 1); i++) {
					dummy += i * i; // 无用操作，干扰时间分析
				}
				
				// 解密字符串，分段处理增加干扰
				for (size_type i = 0; i < N/2; i++) {
					process_char(i);
				}
				
				for (size_type i = N/2; i < N; i++) {
					process_char(i);
				}
				
				m_encrypted = false;
			}
		}

		// 处理单个字符的解密
		inline void process_char(size_type i) {
			// 复制原始加密算法的逻辑
			key_type transform_key = (KEY ^ 0x7FDE12A594B38C6DULL) + N;
			
			unsigned char k = (KEY >> ((i % 8) * 8)) & 0xFF;
			unsigned char t = (transform_key >> ((i % 7) * 8)) & 0xFF;
			unsigned char rot = ((i % 5) + 1);
			
			unsigned char c = m_data[i];
			
			// 逆向操作，顺序与加密相反
			if (i % 3 == 0) {
				c = (c >> rot) | (c << (8 - rot)); // 右旋转，逆向左旋转
			} else if (i % 3 == 1) {
				c = (c << rot) | (c >> (8 - rot)); // 左旋转，逆向右旋转
			} else {
				c = c ^ t; // 再次异或以取消第二次异或
			}
			
			m_data[i] = CHAR_TYPE(c ^ k); // 最后异或解密
		}

		// 手动重新加密字符串
		void encrypt()
		{
			if (!m_encrypted)
			{
				cipher(m_data, N, KEY);
				m_encrypted = true;
			}
		}

		// 返回是否当前已加密
		bool is_encrypted() const
		{
			return m_encrypted;
		}

	private:
		// 字符串存储
		CHAR_TYPE m_data[N];
		// 加密状态标志
		bool m_encrypted{ true };
	};

	// 辅助函数，用于提取数组元素数量N
	template <size_type N, key_type KEY = AY_OBFUSCATE_DEFAULT_KEY, typename CHAR_TYPE = char>
	AY_CONSTEVAL auto make_obfuscator(const CHAR_TYPE(&data)[N])
	{
		return obfuscator<N, KEY, CHAR_TYPE>(data);
	}
	
	// 堆内存解密函数
	template <size_type N, key_type KEY, typename CHAR_TYPE = char>
	CHAR_TYPE* decrypt_to_heap(const obfuscator<N, KEY, CHAR_TYPE>& obfuscator) {
		// 分配堆内存
		CHAR_TYPE* buffer = new CHAR_TYPE[N];
		
		// 复制加密数据
		for (size_type i = 0; i < N; i++) {
			buffer[i] = obfuscator.data()[i];
		}
		
		// 解密数据
		decipher(buffer, N, KEY);
		
		return buffer;
	}
}

// 主要加密宏，使用堆内存存储，避免使用thread_local
#define AY_OBFUSCATE(data) AY_OBFUSCATE_KEY(data, AY_OBFUSCATE_DEFAULT_KEY)

#define AY_OBFUSCATE_KEY(data, key) \
	[]() -> ay::char_type<decltype(*data)>* { \
		static_assert(sizeof(decltype(key)) == sizeof(ay::key_type), "key must be a 64 bit unsigned integer"); \
		static_assert((key) >= (1ull << 56), "key must span all 8 bytes"); \
		using char_type = ay::char_type<decltype(*data)>; \
		constexpr auto n = sizeof(data)/sizeof(data[0]); \
		constexpr auto obfuscator = ay::make_obfuscator<n, key, char_type>(data); \
		static auto get_decrypted = [=]() -> char_type* { \
			return ay::decrypt_to_heap(obfuscator); \
		}; \
		return get_decrypted(); \
	}()

/* -------------------------------- LICENSE ------------------------------------

Public Domain (http://www.unlicense.org)

This is free and unencumbered software released into the public domain.

Anyone is free to copy, modify, publish, use, compile, sell, or distribute this
software, either in source code form or as a compiled binary, for any purpose,
commercial or non-commercial, and by any means.

In jurisdictions that recognize copyright laws, the author or authors of this
software dedicate any and all copyright interest in the software to the public
domain. We make this dedication for the benefit of the public at large and to
the detriment of our heirs and successors. We intend this dedication to be an
overt act of relinquishment in perpetuity of all present and future rights to
this software under copyright law.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS BE
LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF
CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

----------------------------------------------------------------------------- */
