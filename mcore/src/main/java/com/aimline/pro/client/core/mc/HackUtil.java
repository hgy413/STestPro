package com.aimline.pro.client.core.mc;

import android.os.Build;
import android.text.TextUtils;
import android.util.Log;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.lang.reflect.Array;
import java.lang.reflect.Constructor;
import java.lang.reflect.Field;
import java.lang.reflect.Method;
import java.net.JarURLConnection;
import java.net.URL;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Enumeration;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.regex.Pattern;
import java.util.zip.ZipEntry;
import java.util.zip.ZipException;
import java.util.zip.ZipFile;

import dalvik.system.DexClassLoader;
import dalvik.system.DexFile;

public class HackUtil {
    private static Map<String, ClassLoader> sLoaders = new HashMap();
    private static boolean isYunOs = false;
    private static boolean mBool2 = true;
    private static Class PathClassLoaderClass;
    private static Class BaseDexClassLoaderClass;
    private static Method ClassLoaderFindResources;
    private static Method ClassLoaderFindResource;
    private static final ClassLoader bootstrapLoader = Object.class.getClassLoader();
    private static final ClassLoader systemLoader = ClassLoader.getSystemClassLoader();
    private static String CLASSES_DEX = "classes.dex";
    private static final Pattern SAFE_FILENAME_PATTERN = Pattern.compile("[\\w%+,./=_-]+");

    static {
        try {
            PathClassLoaderClass = Class.forName("dalvik.system.PathClassLoader");
        } catch (Exception e) {
            PathClassLoaderClass = null;
        }
        try {
            BaseDexClassLoaderClass = Class.forName("dalvik.system.BaseDexClassLoader");
        } catch (Exception e) {
            BaseDexClassLoaderClass = null;
        }
        try {
            ClassLoaderFindResources = ClassLoader.class.getDeclaredMethod("findResources", String.class);
            ClassLoaderFindResources.setAccessible(true);
        } catch (Exception e) {
            ClassLoaderFindResources = null;
        }
        try {
            ClassLoaderFindResource = ClassLoader.class.getDeclaredMethod("findResource", String.class);
            ClassLoaderFindResource.setAccessible(true);
        } catch (Exception e) {
            ClassLoaderFindResource = null;
        }
    }

    public static ClassLoader addJarToClassLoaderList(String strPlatformFilePath,
                                                      String strPlatformFileParent,
                                                      String strLibDir,
                                                      ClassLoader classLoader,
                                                      boolean isAppendInsert,
                                                      boolean isDelete) {
        copyNativeBinaries(strPlatformFilePath, strLibDir, isDelete);
        if (!mBool2 && tryMakeDex(strPlatformFilePath, strPlatformFileParent, strLibDir, classLoader, isAppendInsert)) {
            return classLoader;
        }
        if (!mBool2) {
            return null;
        }
        ClassLoader parent = classLoader.getParent();
        while (true) {
            if (parent == null) {
                parent = null;
                break;
            }
            if (!DexClassLoader.class.isInstance(parent)) {
                if (PathClassLoaderClass != null && PathClassLoaderClass.isInstance(parent) && checkClassLoader(parent)) {
                    break;
                }
            } else if (checkClassLoader(parent)) {
                break;
            }
            parent = parent.getParent();
        }
        if (parent == null) {
            ClassLoader newClassLoader = getNewClassLoader(strPlatformFilePath, strPlatformFileParent, strLibDir, classLoader.getParent());
            setFieldValue(classLoader, "parent", newClassLoader, true);
            return newClassLoader;
        }
        if (parent != null) {
            tryMakeDex(strPlatformFilePath, strPlatformFileParent, strLibDir, parent, isAppendInsert);
        }
        return parent;
    }

    public static boolean copyNativeBinaries(String strPlatformFilePath, String strLibDir, boolean isDelete) {
        File platformFile = new File(strPlatformFilePath);
        if (!platformFile.exists()) {
            return false;
        }
        if (strLibDir == null) {
            return true;
        }
        if (!platformFile.getParent().equals(strLibDir)) {
            try {
                Class.forName("com.android.internal.content.NativeLibraryHelper").getDeclaredMethod("copyNativeBinariesIfNeededLI", File.class, File.class)
                        .invoke(null, platformFile, new File(strLibDir));
                return true;
            } catch (Exception unused) {
                try {
                    Class.forName("com.android.internal.content.NativeLibraryHelper").getDeclaredMethod("copyNativeBinariesLI", File.class, File.class)
                            .invoke(null, platformFile, new File(strLibDir));
                    return true;
                } catch (Exception unused2) {
                    return copyToAbiList(strLibDir, new File(strPlatformFilePath), isDelete);
                }
            }
        } else {
            throw new RuntimeException("ERROR: libraryPath shouldn't be the same as jarPath,please using other private directory for libraryPath!");
        }
    }

    // 清除 /data/data/${pkgname}/.platformcache/lib 或 /data/data/${pkgname}/.platformcache/lib_main
    private static void deleteDir(String strLibDir) {
        File[] listFiles;
        File file = new File(strLibDir);
        if (file.exists() && (listFiles = file.listFiles()) != null) {
            for (int i = 0; i < listFiles.length; i++) {
                if (!listFiles[i].delete()) {
                    Log.w("HKUtil", "Could not delete native binary: " + listFiles[i].getPath());
                }
            }
        }
    }

    private static Field getField(Class<?> cls, String fieldName) throws NoSuchFieldException {
        try {
            return cls.getDeclaredField(fieldName);
        } catch (NoSuchFieldException e) {
            while (true) { // 从父窗口去找
                cls = cls.getSuperclass();
                if (cls == null || cls.equals(Object.class)) {
                    throw e;
                }
                try {
                    return cls.getDeclaredField(fieldName);
                } catch (NoSuchFieldException unused) {
                }
            }
        }
    }

    public static void setFieldValue(Object obj, String fieldName, Object value, boolean isIgnoreException) {
        try {
            Field field = getField(obj.getClass(), fieldName);
            field.setAccessible(true);
            field.set(obj, value);
        } catch (IllegalAccessException e) {
            throw new IllegalAccessError(e.getMessage());
        } catch (IllegalArgumentException e1) {
            throw e1;
        } catch (Exception e2) {
            if (!isIgnoreException) {
                e2.printStackTrace();
            }
        }
    }

    public static Object getStaticFieldObject(String className, String filedName, boolean isIgnoreException) {
        try {
            Field field = getField(Class.forName(className), filedName);
            field.setAccessible(true);
            return field.get(null);
        } catch (IllegalAccessException e) {
            throw new IllegalAccessError(e.getMessage());
        } catch (IllegalArgumentException e1) {
            throw e1;
        } catch (Exception e2) {
            if (!isIgnoreException) {
                e2.printStackTrace();
            }
            return null;
        }
    }

    public static String[] getSupportedAbis() {
        String strAbi = null;
        if (Build.VERSION.SDK_INT < 21) {
            try {
                Method declaredMethod = Class.forName("android.os.SystemProperties").getDeclaredMethod("get", String.class, String.class);
                declaredMethod.setAccessible(true);
                strAbi = (String) declaredMethod.invoke(null, "ro.product.cpu.abi2", null);
            } catch (Exception e) {
                //
            }
            return new String[]{Build.CPU_ABI, strAbi};
        } else {
            try {
                // http://aospxref.com/android-10.0.0_r47/xref/libcore/libart/src/main/java/dalvik/system/VMRuntime.java
                Class<?> cls = Class.forName("dalvik.system.VMRuntime");
                Method is64BitMethod = cls.getDeclaredMethod("is64Bit");
                Object object = cls.getDeclaredMethod("getRuntime").invoke(null);
                if ((Boolean) is64BitMethod.invoke(object)) {
                    return (String[]) getStaticFieldObject(Build.class.getName(), "SUPPORTED_64_BIT_ABIS", false);
                }
                return (String[]) getStaticFieldObject(Build.class.getName(), "SUPPORTED_32_BIT_ABIS", false);
            } catch (Exception e) {
                return new String[]{Build.CPU_ABI};
            }
        }
    }

    private static boolean copyToAbiList(String strLibDir, File platformFile, boolean isDelete) {
        if (isDelete) {
            deleteDir(strLibDir);
        }
        try {
            String[] strAbis = getSupportedAbis();
            if (strAbis == null) {
                return true;
            }
            for (String abi : strAbis) {
                if (abi != null) {
                    int ret = copyToAbi(strLibDir, platformFile, abi);
                    if (ret != 2 && ret == 0) {
                        return true;
                    }
                }
            }
            return true;
        } catch (ZipException e2) {
            Log.w("HKUtil", "Failed to extract data from package file", e2);
            return false;
        } catch (IOException e3) {
            Log.w("HKUtil", "Failed to cache package shared libs", e3);
            return false;
        } catch (Exception e4) {
            e4.printStackTrace();
            return false;
        }
    }

    private static int copyToAbi(String strLibDir, File platformFile, String abi) throws IOException, ZipException {
        int lastIndexOf;
        File libDirFile = new File(strLibDir);
        int libPrefixLen = "lib/".length();
        int abiLen = abi.length();
        int libLen = "lib".length();
        int minLen = libPrefixLen + 2 + libLen + 1 + ".so".length(); // 在zip的遍历中，只有超过这，才有可能是我们的目标文件

        ZipFile zipFile = new ZipFile(platformFile);
        Enumeration<? extends ZipEntry> entries = zipFile.entries();
        boolean isMatchLib = false;
        boolean isMatch = false;
        while (entries.hasMoreElements()) {
            ZipEntry zipEntry = entries.nextElement();
            if (!zipEntry.isDirectory()) {
                String name = zipEntry.getName();
                if (name.length() >= minLen && name.endsWith(".so") && name.startsWith("lib/") && (lastIndexOf = name.lastIndexOf(47)) >= 0) {
                    int thisStart = lastIndexOf + 1;
                    if (name.regionMatches(thisStart, "lib", 0, libLen)) {
                        if (lastIndexOf == libPrefixLen + abiLen) {
                            if (name.regionMatches(libPrefixLen, abi, 0, abiLen)) {
                                String fileName = name.substring(thisStart);
                                if (isPatternMatch(new File(fileName))) {
                                    File destFile = new File(libDirFile.getPath() + File.separator + fileName);
                                    libDirFile.mkdirs();
                                    copyZipToFile(zipFile, zipEntry, libDirFile, destFile);
                                    isMatchLib = true;
                                    isMatch = true;
                                }
                            }
                        }
                        isMatchLib = true;
                    }
                }
            }
        }
        if (!isMatchLib) {
            return 1;
        }
        if (!isMatch) {
            return 2;
        }
        return 0;
    }

    public static void copyZipToFile(ZipFile zipFile, ZipEntry zipEntry, File libDirFile, File destFile) throws IOException {
        InputStream input = zipFile.getInputStream(zipEntry);
        try {
            File tempFile = File.createTempFile("tmp", "tmp", libDirFile);
            String path = tempFile.getPath();
            if (!copyToFile(input, tempFile) || !tempFile.setLastModified(zipEntry.getTime()) || setFilePermissions(path, 493, -1, -1) != 0 || !tempFile.renameTo(destFile)) {
                tempFile.delete();
                throw new IOException("Couldn't create cached binary " + destFile + " in " + libDirFile);
            }
        } catch (Throwable e) {
            //
        } finally {
            input.close();
        }
    }

    public static boolean isPatternMatch(File file) {
        return SAFE_FILENAME_PATTERN.matcher(file.getPath()).matches();
    }

    public static int setFilePermissions(String path, int mode, int uid, int gid) {
        try {
            Method declaredMethod = Class.forName("android.os.FileUtils").getDeclaredMethod("setPermissions", String.class, Integer.TYPE, Integer.TYPE, Integer.TYPE);
            declaredMethod.setAccessible(true);
            return ((int) declaredMethod.invoke(null, path, mode, uid, gid));
        } catch (Exception unused) {
            return -1;
        }
    }

    public static boolean copyToFile(InputStream inputStream, File destFile) {
        try {
            if (destFile.exists()) {
                destFile.delete();
            }
            FileOutputStream output = new FileOutputStream(destFile);
            try {
                byte[] bytes = new byte[4096];
                while (true) {
                    int read = inputStream.read(bytes);
                    if (read >= 0) {
                        output.write(bytes, 0, read);
                    } else {
                        output.close();
                        return true;
                    }
                }
            } catch (Throwable th) {
                output.close();
                throw th;
            }
        } catch (IOException unused) {
            return false;
        }
    }

    private static Object[] expandFieldList(Class<?> cls_Element, Object[] dexElement, Object[] extraElements, boolean isAppendInsert) {
        Object[] combined = (Object[]) Array.newInstance(cls_Element, dexElement.length + extraElements.length);
        if (isAppendInsert) {
            System.arraycopy(dexElement, 0, combined, 0, dexElement.length);
            System.arraycopy(extraElements, 0, combined, dexElement.length, extraElements.length);
        } else {
            System.arraycopy(extraElements, 0, combined, 0, extraElements.length);
            System.arraycopy(dexElement, 0, combined, extraElements.length, dexElement.length);
        }
        return combined;
    }

    public static boolean addJarToClassLoader(String strPlatformFilePath, String strPlatformFileParent, String strLibDir, ClassLoader classLoader, boolean isAppendInsert, boolean isDelete) {
        copyNativeBinaries(strPlatformFilePath, strLibDir, isDelete);
        return tryMakeDex(strPlatformFilePath, strPlatformFileParent, strLibDir, classLoader, isAppendInsert);
    }

    public static boolean tryMakeDex(String strPlatformFilePath, String strPlatformFileParent, String strLibDir, ClassLoader classLoader, boolean isAppendInsert) {
        ClassLoader classLoader_find = sLoaders.get(strPlatformFilePath);
        if (classLoader_find != null && classLoader_find == classLoader) {
            return true;
        }

        boolean ret = makeDex(strPlatformFilePath, strPlatformFileParent, strLibDir, classLoader, isAppendInsert);
        if (!ret) {
            ret = makeDex2(strPlatformFilePath, strPlatformFileParent, strLibDir, classLoader, isAppendInsert);
        }

        if (ret) {
            sLoaders.put(strPlatformFilePath, classLoader);
        }

        return ret;
    }

    private static boolean makeDex(String strPlatformFilePath, String strPlatformFileParent, String strLibDir, ClassLoader classLoader, boolean isAppendInsert) {
        if (BaseDexClassLoaderClass != null && (BaseDexClassLoaderClass.isInstance(classLoader))) {
            File platFormFile = new File(strPlatformFilePath);
            if (!platFormFile.exists()) {
                return false;
            }

            Object dexPathList = null;
            Object[] extraElements = null;
            Object[] dexElement = null;
            Object[] combined = null;
            Object[] native_extraElements = null;
            Method m_makePathElements = null;
            Class<?> cls_DexPathList = null;
            Class<?> cls_Element = null;
            Class<?> cls_NativeLibraryElement = null;
            Field f_dexElements = null;
            Field f_nativeLibraryPathElements = null;
            ArrayList<File> fileList = new ArrayList();

            try {
                Field f_pathList = BaseDexClassLoaderClass.getDeclaredField("pathList");
                f_pathList.setAccessible(true);
                dexPathList = f_pathList.get(classLoader);

                cls_DexPathList = Class.forName("dalvik.system.DexPathList");
                f_dexElements = cls_DexPathList.getDeclaredField("dexElements");
                f_dexElements.setAccessible(true);
                dexElement = (Object[]) f_dexElements.get(dexPathList);

                fileList.add(platFormFile);

                // 尝试不同的m_makePathElements.invoke, 制作extraElements
                try {
                    m_makePathElements = cls_DexPathList.getDeclaredMethod("makeDexElements", List.class, File.class, List.class, ClassLoader.class);
                    m_makePathElements.setAccessible(true);
                    Object[] args = new Object[4];
                    args[0] = fileList;
                    args[1] = strPlatformFileParent != null ? new File(strPlatformFileParent) : null;
                    args[2] = new ArrayList();
                    args[3] = classLoader;
                    extraElements = (Object[]) m_makePathElements.invoke(null, args);
                } catch (Exception unused) {
                    try {
                        m_makePathElements = cls_DexPathList.getDeclaredMethod("makePathElements", List.class, File.class, List.class);
                        m_makePathElements.setAccessible(true);
                        extraElements = (Object[]) m_makePathElements.invoke(null, fileList, new File(strPlatformFileParent), new ArrayList());
                    } catch (Exception unused2) {
                        try {
                            m_makePathElements = cls_DexPathList.getDeclaredMethod("makePathElements", ArrayList.class, File.class, ArrayList.class);
                            m_makePathElements.setAccessible(true);
                            extraElements = (Object[]) m_makePathElements.invoke(null, fileList, new File(strPlatformFileParent), new ArrayList());
                        } catch (Exception unused3) { // 最后尝试，再不成功就退出了
                            m_makePathElements = cls_DexPathList.getDeclaredMethod("makePathElements", ArrayList.class, File.class);
                            m_makePathElements.setAccessible(true);
                            extraElements = (Object[]) m_makePathElements.invoke(null, fileList, new File(strPlatformFileParent));
                        }
                    }
                }

                if (extraElements == null) {// 最后尝试，再不成功就退出了
                    return false;
                }

                // extraElements插入dexElement，并更新到dexPathList中
                cls_Element = Class.forName("dalvik.system.DexPathList$Element");
                combined = expandFieldList(cls_Element, dexElement, extraElements, isAppendInsert);
                f_dexElements.set(dexPathList, combined);
                if (TextUtils.isEmpty(strLibDir)) {
                    return true;
                }

                // 把dexPathList设置进v_nativeLibraryDirectories中
                Field f_nativeLibraryDirectories = cls_DexPathList.getDeclaredField("nativeLibraryDirectories");
                f_nativeLibraryDirectories.setAccessible(true);
                Object v_nativeLibraryDirectories = f_nativeLibraryDirectories.get(dexPathList);
                if (v_nativeLibraryDirectories instanceof Object[]) {
                    f_nativeLibraryDirectories.set(dexPathList, expandFieldList(File.class, ((Object[]) v_nativeLibraryDirectories), new File[]{new File(strLibDir)}, isAppendInsert));
                } else if (v_nativeLibraryDirectories instanceof List) {
                    ((List) v_nativeLibraryDirectories).add(new File(strLibDir));
                }

                // 尝试去取 nativeLibraryPathElements 对象
                try {
                    f_nativeLibraryPathElements = cls_DexPathList.getDeclaredField("nativeLibraryPathElements");
                    f_nativeLibraryPathElements.setAccessible(true);
                } catch (Exception e) {
                    f_nativeLibraryPathElements = null;
                }

                if (f_nativeLibraryPathElements == null) { // 如果没有，就返回成功
                    return true;
                }

                // 有就取到 native_extraElements
                try {
                    cls_NativeLibraryElement = Class.forName("dalvik.system.DexPathList$NativeLibraryElement");
                    Method m_native_makePathElements = cls_DexPathList.getDeclaredMethod("makePathElements", List.class);
                    m_native_makePathElements.setAccessible(true);
                    native_extraElements = (Object[]) m_native_makePathElements.invoke(null, fileList);
                } catch (Exception unused6) {
                    cls_NativeLibraryElement = Class.forName("dalvik.system.DexPathList$Element");
                    Method m_native_makePathElements = cls_DexPathList.getDeclaredMethod("makePathElements", List.class, File.class, List.class);
                    m_native_makePathElements.setAccessible(true);
                    native_extraElements = (Object[]) m_native_makePathElements.invoke(null, fileList, null, new ArrayList());
                }

                if (native_extraElements == null || cls_NativeLibraryElement == null) {
                    return false;
                }

                // 有就把 libDir路径加入native_extraElements
                try {
                    f_nativeLibraryPathElements.set(dexPathList, expandFieldList(cls_NativeLibraryElement, (Object[]) f_nativeLibraryPathElements.get(dexPathList), native_extraElements, false));
                } catch (Exception unused7) {
                }

                return true;
            } catch (Exception e) {
                return false;
            }
        }
        return false;
    }

    private static boolean makeDex2(String strPlatformFilePath, String strPlatformFileParent, String strLibDir, ClassLoader classLoader, boolean isAppendInsert) {
        boolean isUsePathClassLoader;
        Class<DexClassLoader> currentClassLoader;
        Object[] objArr;
        String libPath = strLibDir;
        try {
            if (PathClassLoaderClass != null && PathClassLoaderClass.isInstance(classLoader)) {
                currentClassLoader = PathClassLoaderClass;
                isUsePathClassLoader = true;
            } else if (!DexClassLoader.class.isInstance(classLoader)) {
                return false;
            } else {
                currentClassLoader = DexClassLoader.class;
                isUsePathClassLoader = false;
            }
            if (currentClassLoader == null) {
                return false;
            }
            File platFormFile = new File(strPlatformFilePath);
            if (!platFormFile.exists()) {
                return false;
            }
            try {
                Field f_mDexs = currentClassLoader.getDeclaredField("mDexs");
                f_mDexs.setAccessible(true);
                Object[] v_mDexs = (Object[]) f_mDexs.get(classLoader);
                String v_generateOutputName = null;
                if (!isUsePathClassLoader) {
                    try {
                        Method declaredMethod = currentClassLoader.getDeclaredMethod("generateOutputName", String.class, String.class);
                        declaredMethod.setAccessible(true);
                        v_generateOutputName = (String) declaredMethod.invoke(null, strPlatformFilePath, strPlatformFileParent);
                    } catch (Exception unused) {
                    }
                }
                if (v_generateOutputName == null) {
                    v_generateOutputName = generateOutputName(strPlatformFilePath, strPlatformFileParent);
                }
                Object[] extraElements = expandFieldList(DexFile.class, v_mDexs, new DexFile[]{DexFile.loadDex(strPlatformFilePath, v_generateOutputName, 0)}, isAppendInsert);
                Field f_mFiles = currentClassLoader.getDeclaredField("mFiles");
                f_mFiles.setAccessible(true);
                Object[] extraElements2 = expandFieldList(File.class, (Object[]) f_mFiles.get(classLoader), new File[]{platFormFile}, isAppendInsert);
                ZipFile zipFile = new ZipFile(platFormFile);
                Field f_mZips = currentClassLoader.getDeclaredField("mZips");
                f_mZips.setAccessible(true);
                Object[] extraElements3 = expandFieldList(ZipFile.class, (Object[]) f_mZips.get(classLoader), new ZipFile[]{zipFile}, isAppendInsert);
                try {
                    Field f_libraryPathElements = currentClassLoader.getDeclaredField("libraryPathElements");
                    f_libraryPathElements.setAccessible(true);
                    List v_libraryPathElements = (List) f_libraryPathElements.get(classLoader);
                    if (!libPath.endsWith("/")) {
                        libPath = libPath + "/";
                    }
                    if (v_libraryPathElements instanceof List) {
                        if (!isAppendInsert) {
                            v_libraryPathElements.add(0, libPath);
                        } else {
                            v_libraryPathElements.add(libPath);
                        }
                    }
                    objArr = extraElements;
                } catch (Exception unused2) {
                    Field f_mLibPaths = currentClassLoader.getDeclaredField("mLibPaths");
                    f_mLibPaths.setAccessible(true);
                    Object[] v_mLibPaths = (Object[]) f_mLibPaths.get(classLoader);
                    if (!libPath.endsWith("/")) {
                        libPath = libPath + "/";
                    }
                    objArr = extraElements;
                    f_mLibPaths.set(classLoader, expandFieldList(String.class, v_mLibPaths, new String[]{libPath}, isAppendInsert));
                }
                if (isUsePathClassLoader) {
                    Field f_mPaths = currentClassLoader.getDeclaredField("mPaths");
                    f_mPaths.setAccessible(true);
                    f_mPaths.set(classLoader, expandFieldList(String.class, (Object[]) f_mPaths.get(classLoader), new String[]{strPlatformFilePath}, isAppendInsert));
                }
                f_mFiles.set(classLoader, extraElements2);
                f_mZips.set(classLoader, extraElements3);
                f_mDexs.set(classLoader, objArr);
                return true;
            } catch (Exception unused3) {
                if (isUsePathClassLoader && !isYunOs) {
                    try {
                        currentClassLoader.getDeclaredField("mLexs");
                        isYunOs = true;
                    } catch (Exception unused4) {
                    }
                }
                return false;
            }
        } catch (Exception e2) {
            e2.printStackTrace();
            return false;
        }
    }

    private static String generateOutputName(String strPlatformFilePath, String strPlatformFileParent) {
        StringBuilder outputBuf = new StringBuilder(80);
        outputBuf.append(strPlatformFileParent);
        if (!strPlatformFileParent.endsWith("/")) {
            outputBuf.append("/");
        }

        int iFind = strPlatformFilePath.lastIndexOf("/");
        if (iFind >= 0) {
            strPlatformFilePath = strPlatformFilePath.substring(iFind + 1);
        }

        int iFind1 = strPlatformFilePath.lastIndexOf(".");
        if (iFind1 < 0) {
            outputBuf.append(strPlatformFilePath);
        } else {
            outputBuf.append(strPlatformFilePath, 0, iFind1);
        }

        outputBuf.append(isYunOs ? ".lex" : ".dex");
        return outputBuf.toString();
    }

    private static boolean checkClassLoader(ClassLoader classLoader) {
        if (classLoader == null) {
            return false;
        }
        Enumeration resouce_enum = null;
        Enumeration resource_s = null;
        URL resourceUrl = null;

        // 初始化 resouce_enum
        try {
            if (ClassLoaderFindResources != null) {
                resource_s = (Enumeration) ClassLoaderFindResources.invoke(classLoader, CLASSES_DEX);
            }
            if (resource_s.hasMoreElements()) {
                resouce_enum = resource_s;
            } else {
                try {
                    if (ClassLoaderFindResource != null) {
                        resourceUrl = (URL) ClassLoaderFindResource.invoke(classLoader, CLASSES_DEX);
                    }

                    if (resourceUrl != null) {
                        ArrayList list = new ArrayList();
                        list.add(resourceUrl);
                        resouce_enum = Collections.enumeration(list);
                    }
                } catch (Exception e) {
                    resouce_enum = resource_s;
                }
            }
        } catch (Exception e) {
        }

        if (resouce_enum != null && (resouce_enum.hasMoreElements())) {
            while (resouce_enum.hasMoreElements()) {
                URL url = (URL) resouce_enum.nextElement();
                if (url == null) {
                    continue;
                }

                try {
                    JarURLConnection v0_1 = (JarURLConnection) url.openConnection();
                    v0_1.getJarEntry();
                    v0_1.getJarFile().getName();
                } catch (Exception unused_ex) {
                }
            }
            return true;
        }

        return false;
    }

    private static ClassLoader getNewClassLoader(String strPlatformFilePath, String strPlatformFileParent, String strLibDir, ClassLoader classLoader) {
        ClassLoader classLoader2;
        ClassLoader classLoader3 = null;
        if (PathClassLoaderClass != null) {
            try {
                Constructor declaredConstructor = PathClassLoaderClass.getDeclaredConstructor(String.class, ClassLoader.class);
                declaredConstructor.setAccessible(true);
                classLoader2 = (ClassLoader) declaredConstructor.newInstance(".", classLoader);
                try {
                    Class.forName("xxx.yyy.zzz.ensureInit", false, classLoader2);
                } catch (Exception unused) {
                }
            } catch (Exception unused2) {
                classLoader2 = null;
            }
            if (classLoader2 != null && tryMakeDex(strPlatformFilePath, strPlatformFileParent, strLibDir, classLoader2, false)) {
                classLoader3 = classLoader2;
            }
        }
        return classLoader3 == null ? new DexClassLoader(strPlatformFilePath, strPlatformFileParent, strLibDir, classLoader) : classLoader3;
    }
}
