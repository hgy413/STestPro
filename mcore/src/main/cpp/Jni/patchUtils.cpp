#include <unistd.h>
#include <fcntl.h>
#include "patchUtils.h"
#include "jni_helper.h"
#include "core/log.h"

std::vector<byteFixInfoPtr> mByteFixInfoArray;

void patchUtils::parseData(jstring patchData) {
    ScopeUtfString s_patchData(patchData);
    std::string strPatchData = s_patchData.c_str();
    if (!strPatchData.empty()) {
        mByteFixInfoArray.clear();
        strPatchData = strPatchData += "\r\n"; // 最后加一个
        int iStart = 0;
        int iEnd = -1;
        while ((iEnd = strPatchData.find("\r\n", iStart)) != std::string::npos) {
            std::string strLine = strPatchData.substr(iStart, iEnd - iStart);
            if (!strstr(strLine.c_str(), "Address")) { // 跳过 Address	Length	Patched bytes
                LOGE("parseData[%04x-%04x]:%s", iStart, iEnd, strLine.c_str());
                std::vector<std::string> configs = parseSplit(strLine, "\t");
                if (3 == configs.size()) {
                    for (int i = 0; i < configs.size(); ++i) {
                        LOGE(" [%d]:%s", i, configs[i].c_str());
                    }
                    byteFixInfo *info = new byteFixInfo();
                    info->offset = strtoll(configs[0].c_str(), NULL, 16);
                    info->bitsize = strtoll(configs[1].c_str(), NULL, 16);
                    info->bits = new unsigned char[info->bitsize];
                    parseStrReplace(configs[2], " ", "");
                    parseHexStrToByte(configs[2].c_str(), info->bits);

                    if (parseByteToHexStr(info->bits, info->bitsize).length() !=
                        configs[2].length()) {
                        // 这里可以用于二次校验，确认数据解析正确
                        LOGE("patch error2[%04x-%04x]:%s", iStart, iEnd, strLine.c_str());
                        delete[]info;
                    } else {
                        mByteFixInfoArray.push_back(info);
                        LOGE("ByteFixInfo offset:%llx\nbitsize:%08x\nbits:%s",
                              info->offset, info->bitsize,
                              parseByteToHexStr(info->bits, info->bitsize).c_str());
                    }
                } else {
                    LOGE("patch error[%04x-%04x]:%s", iStart, iEnd, strLine.c_str());
                }
            }
            iStart = iEnd + 2;
        }
    }
}

void patchUtils::patchData(jstring soPath) {
    ScopeUtfString s_Path(soPath);
    std::string strPath = s_Path.c_str();
    patchData(strPath);
}

void patchUtils::patchData(std::string strPath) {
    if (!strPath.empty() && strstr(strPath.c_str(), "libgame-BPM-GooglePlay")) {
        LOGE("patchData:%s", strPath.c_str());
        LOGE("patchData mByteFixInfoArray.size:%d", mByteFixInfoArray.size());
        if (mByteFixInfoArray.size() > 0) {
            int fd = open(strPath.c_str(), O_WRONLY);
            for (int i = 0; i < mByteFixInfoArray.size(); ++i) {
                byteFixInfoPtr info = mByteFixInfoArray[i];
                LOGE("patchData ByteFixInfo offset:%llx\nbitsize:%08x\nbits:%s",
                     info->offset, info->bitsize,
                     parseByteToHexStr(info->bits, info->bitsize).c_str());
#if defined(__LP64__)
                lseek64(fd, info->offset, SEEK_SET);
#else
                lseek(fd, info->offset, SEEK_SET);
#endif
                int iWriteSize = write(fd, info->bits, info->bitsize);
                LOGE("patchData iWriteSize:%d", iWriteSize);
            }
            close(fd);
        }
    }
}

std::vector<std::string> patchUtils::parseSplit(std::string s, std::string delimiter) {
    std::vector<std::string> tokens;
    size_t pos = 0;
    std::string token;
    while ((pos = s.find(delimiter)) != std::string::npos) {
        token = s.substr(0, pos);
        tokens.push_back(token);
        s.erase(0, pos + delimiter.length());
    }
    if (int(s.length()) > 0) {
        tokens.push_back(s);
    }
    return tokens;
}

int patchUtils::parseHexStrToByte(const char s[], unsigned char bits[]) {
    int i, n = 0;
    for (i = 0; s[i]; i += 2) {
        if (s[i] >= 'A' && s[i] <= 'F')
            bits[n] = s[i] - 'A' + 10;
        else bits[n] = s[i] - '0';
        if (s[i + 1] >= 'A' && s[i + 1] <= 'F')
            bits[n] = (bits[n] << 4) | (s[i + 1] - 'A' + 10);
        else bits[n] = (bits[n] << 4) | (s[i + 1] - '0');
        ++n;
    }
    return n;
}

void patchUtils::parseStrReplace(std::string &strBase, std::string strSrc, std::string strDes) {
    std::string::size_type pos = 0;
    std::string::size_type srcLen = strSrc.size();
    std::string::size_type desLen = strDes.size();
    pos = strBase.find(strSrc, pos);
    while ((pos != std::string::npos)) {
        strBase.replace(pos, srcLen, strDes);
        pos = strBase.find(strSrc, (pos + desLen));
    }
}

std::string patchUtils::parseByteToHexStr(unsigned char *bits, int bitsize) {
    if (bits == NULL) {
        return "";
    }
    std::string buff;
    const int len = bitsize;
    for (int j = 0; j < len; j++) {
        int high = bits[j] / 16, low = bits[j] % 16;
        buff += (high < 10) ? ('0' + high) : ('A' + high - 10);
        buff += (low < 10) ? ('0' + low) : ('A' + low - 10);
    }
    return buff;
}