package com.aimline.pro.client.core.mc;

import android.annotation.SuppressLint;
import android.app.Application;
import android.content.Context;
import android.content.SharedPreferences;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.os.Build;
import android.text.TextUtils;

import com.aimline.pro.helper.utils.VLog;

import org.json.JSONArray;
import org.json.JSONException;
import org.json.JSONObject;

import java.io.File;
import java.io.FileOutputStream;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.io.RandomAccessFile;
import java.lang.reflect.Method;
import java.nio.channels.FileLock;
import java.util.Enumeration;
import java.util.HashMap;
import java.util.HashSet;
import java.util.Iterator;
import java.util.LinkedHashSet;
import java.util.Map;
import java.util.Set;
import java.util.concurrent.atomic.AtomicInteger;
import java.util.zip.ZipEntry;
import java.util.zip.ZipFile;

/**
 * MA SDK管理器 - 统一管理SDK的版本控制、文件操作和配置存储
 * 
 * 主要功能：
 * 1. SDK版本检测和管理 - 基于APK最后修改时间检测版本变化
 * 2. SDK文件提取和目录管理 - 使用双目录轮换策略避免冲突
 * 3. 进程管理 - 确保只在主进程中执行SDK操作
 * 4. 配置持久化 - 使用JSON文件存储版本信息
 * 5. 文件操作工具 - 提供复制、删除、解压等功能
 */
public class MaSDKManager {
    
    private static final String TAG = "MaSDKManager";
    private static final int BUFFER_SIZE = 8192;
    
    // 单例实例
    private static MaSDKManager instance;
    
    // 应用相关
    private final Application application;
    private final PackageInfo packageInfo;
    private static Application currentApplication;
    private static String currentProcessName;
    
    // SDK版本管理
    private final Map<String, SdkVersionManager> sdkVersionManagers = new HashMap<>();
    
    private MaSDKManager(Application application) {
        this.application = application;
        this.packageInfo = getPackageInfoSafely(application);
        VLog.d(TAG, "MaSDKManager initialized successfully");
    }
    
    /**
     * 创建SDK管理器实例
     * @param application 应用程序实例
     * @return SDK管理器实例
     */
    public static MaSDKManager createInstance(Application application) {
        if (instance == null) {
            instance = new MaSDKManager(application);
            VLog.i(TAG, "Created new MaSDKManager instance");
        }
        return instance;
    }
    
    /**
     * 获取SDK管理器实例
     */
    public static MaSDKManager getInstance() {
        return instance;
    }
    
    //========== 进程管理相关方法 ==========
    /**
     * 通过反射ActivityThread获取进程名，避免直接调用隐藏API
     */
    public static String getCurrentProcessNameByActivityThread() {
        try {
            final Method declaredMethod = Class.forName("android.app.ActivityThread", false, Application.class.getClassLoader())
                    .getDeclaredMethod("currentProcessName");
            declaredMethod.setAccessible(true);
            final Object result = declaredMethod.invoke(null);
            if (result instanceof String) {
                return (String) result;
            }
        } catch (Throwable e) {
            VLog.w(TAG, "Failed to get process name via ActivityThread reflection", e);
        }
        return null;
    }
    
    /**
     * 初始化进程管理器
     * @param application 应用程序实例
     */
    public static void initialize(Application application) {
        currentApplication = application;
        currentProcessName = Build.VERSION.SDK_INT >= 28 
            ? Application.getProcessName() 
            : getCurrentProcessNameByActivityThread();
        VLog.d(TAG, "Process initialized: " + currentProcessName);
    }
    
    /**
     * 获取当前进程名称
     */
    public static String getCurrentProcessName() {
        return currentProcessName;
    }
    
    /**
     * 检查当前是否为主进程
     * @return true如果是主进程，否则false
     */
    public static boolean isMainProcess() {
        boolean isMain = currentApplication != null && 
               TextUtils.equals(currentProcessName, currentApplication.getApplicationInfo().processName);
        VLog.d(TAG, "Is main process: " + isMain);
        return isMain;
    }
    
    //========== SDK版本管理相关方法 ==========
    
    /**
     * 获取APK最后修改时间 - 用于版本检测的核心机制
     * @return APK文件的最后修改时间戳
     */
    public long getApkLastModified() {
        long lastModified = new File(packageInfo.applicationInfo.sourceDir).lastModified();
        VLog.d(TAG, "APK last modified time: " + lastModified);
        return lastModified;
    }
    
    /**
     * 获取SDK版本管理器
     * @param directory SDK存储目录
     * @param sdkName SDK名称
     * @return SDK版本管理器实例
     */
    public SdkVersionManager getSdkVersionManager(File directory, String sdkName) {
        synchronized (sdkVersionManagers) {
            SdkVersionManager versionManager = sdkVersionManagers.get(sdkName);
            if (versionManager == null) {
                long apkLastModified = getApkLastModified();
                versionManager = new SdkVersionManager(directory, sdkName, apkLastModified);
                sdkVersionManagers.put(sdkName, versionManager);
                VLog.i(TAG, "Created new SdkVersionManager for: " + sdkName + ", timestamp: " + apkLastModified);
            }
            return versionManager;
        }
    }
    
    /**
     * 提取SDK到指定目录
     * @param versionManager SDK版本管理器
     * @throws IOException 提取过程中的异常
     */
    public void extractSdkToDirectory(SdkVersionManager versionManager) throws IOException {
        String sdkName = versionManager.getSdkName();
        VLog.i(TAG, "Starting SDK extraction: %s", sdkName);
        
        File targetDirectory = versionManager.getNextVersionDirectory();
        if (targetDirectory == null) {
            throw new IOException("Cannot create target directory for SDK extraction");
        }
        
        if (!targetDirectory.mkdirs() && !targetDirectory.exists()) {
            throw new IOException("Failed to create target directory: " + targetDirectory);
        }
        
        File sdkJarFile = new File(targetDirectory, sdkName + ".jar");
        String assetPath = "sdk/" + sdkName + ".jar";
        
        try {
            // 从assets复制jar文件
            copyAssetToFile(application, assetPath, sdkJarFile);
            VLog.d(TAG, "Successfully copied SDK jar file to: " + sdkJarFile.getAbsolutePath());
            
            // 解压lib文件
            extractZipEntries(sdkJarFile, "lib", sdkJarFile.getParentFile());
            VLog.d(TAG, "Successfully extracted lib files from SDK jar");
            
            // 更新版本信息
            versionManager.updateCurrentVersion(targetDirectory.getCanonicalPath());
            VLog.i(TAG, "SDK version updated to new version: %s", targetDirectory.getCanonicalPath());
            
            // 清理旧版本
            versionManager.removePreviousVersion();
            VLog.d(TAG, "Old SDK version cleanup completed");
            
        } catch (Exception e) {
            VLog.e(TAG, "Failed to extract SDK: " + sdkName, e);
            throw new IOException("SDK extraction failed for: " + sdkName, e);
        }
    }
    
    /**
     * 安全地获取包信息
     */
    private PackageInfo getPackageInfoSafely(Application application) {
        try {
            return application.getPackageManager().getPackageInfo(
                application.getPackageName(), 
                PackageManager.GET_META_DATA
            );
        } catch (PackageManager.NameNotFoundException e) {
            VLog.e(TAG, "Failed to get package info", e);
            return null;
        }
    }
    
    //========== 文件操作工具方法 ==========
    
    /**
     * 复制输入流到输出流
     * @param inputStream 输入流
     * @param outputStream 输出流
     * @throws IOException 复制过程中的IO异常
     */
    public static void copyStream(InputStream inputStream, OutputStream outputStream) throws IOException {
        byte[] buffer = new byte[BUFFER_SIZE];
        int bytesRead;
        while ((bytesRead = inputStream.read(buffer)) != -1) {
            outputStream.write(buffer, 0, bytesRead);
        }
    }
    
    /**
     * 递归删除文件或目录
     * @param file 要删除的文件或目录
     * @return true如果删除成功，否则false
     */
    public static boolean deleteRecursively(File file) {
        if (file == null || !file.exists()) {
            return true;
        }
        
        try {
            if (file.isDirectory()) {
                File[] children = file.listFiles();
                if (children != null) {
                    for (File child : children) {
                        deleteRecursively(child);
                    }
                }
            }
            return file.delete();
        } catch (SecurityException e) {
            VLog.e(TAG, "Failed to delete file: " + file.getAbsolutePath(), e);
            return false;
        }
    }
    
    /**
     * 从Assets中复制文件到指定位置
     * @param context 上下文
     * @param assetPath Assets中的文件路径
     * @param destinationFile 目标文件
     * @throws IOException 复制过程中的IO异常
     */
    public static void copyAssetToFile(Context context, String assetPath, File destinationFile) throws IOException {
        try (InputStream assetInputStream = context.getAssets().open(assetPath);
             FileOutputStream fileOutputStream = new FileOutputStream(destinationFile)) {
            copyStream(assetInputStream, fileOutputStream);
        }
    }
    
    /**
     * 从ZIP文件中解压指定前缀的条目到目标目录
     * @param zipFile ZIP文件
     * @param entryPrefix 条目前缀过滤器
     * @param extractToDirectory 解压目标目录
     * @throws IOException 解压过程中的IO异常
     */
    public static void extractZipEntries(File zipFile, String entryPrefix, File extractToDirectory) throws IOException {
        try (ZipFile zip = new ZipFile(zipFile)) {
            Enumeration<? extends ZipEntry> entries = zip.entries();
            
            while (entries.hasMoreElements()) {
                ZipEntry entry = entries.nextElement();
                
                // 只处理指定前缀的非目录条目
                if (entry.getName().startsWith(entryPrefix) && !entry.isDirectory()) {
                    extractZipEntry(zip, entry, extractToDirectory);
                }
            }
        }
    }
    
    /**
     * 解压单个ZIP条目
     */
    private static void extractZipEntry(ZipFile zipFile, ZipEntry entry, File extractToDirectory) throws IOException {
        File extractFile = new File(extractToDirectory, entry.getName());
        
        // 确保父目录存在
        File parentDir = extractFile.getParentFile();
        if (parentDir != null && !parentDir.exists() && !parentDir.mkdirs()) {
            throw new IOException("Failed to create directory: " + parentDir);
        }
        
        try (InputStream entryInputStream = zipFile.getInputStream(entry);
             FileOutputStream fileOutputStream = new FileOutputStream(extractFile)) {
            copyStream(entryInputStream, fileOutputStream);
        }
    }
    
    //========== SDK版本管理内部类 ==========
    
    /**
     * SDK版本管理器 - 负责管理单个SDK的版本信息和安装状态
     */
    public static class SdkVersionManager {
        
        private final JsonPreferences preferences;
        private final boolean isVersionChanged;
        private final boolean isFirstInstall;
        private final String sdkName;
        private final long installTime;
        private final File sdkDirectory;
        
        public SdkVersionManager(File configFile, File sdkDirectory, String sdkName, long installTime) {
            this.sdkName = sdkName;
            this.sdkDirectory = sdkDirectory;
            this.installTime = installTime;
            
            this.preferences = new JsonPreferences(configFile, false);
            long savedInstallTime = preferences.getLong("installTime", 0L);
            long firstInstallTime = preferences.getLong("firstInstallTime", 0L);
            
            this.isVersionChanged = installTime != savedInstallTime;
            this.isFirstInstall = firstInstallTime == 0;
            
            // 详细的版本检测日志
            if (isVersionChanged) {
                if (isFirstInstall) {
                    VLog.i(TAG, "First time install SDK: %s, install timestamp: %d", sdkName, installTime);
                } else {
                    VLog.i(TAG, "SDK version changed detected: %s, old timestamp: %d, new timestamp: %d", 
                        sdkName, savedInstallTime, installTime);
                }
            } else {
                VLog.d(TAG, "Reusing current SDK version: %s, timestamp: %d", sdkName, installTime);
            }
        }
        
        public SdkVersionManager(File directory, String sdkName, long installTime) {
            this(new File(directory, sdkName + ".json"), directory, sdkName, installTime);
        }
        
        /**
         * 获取下一个版本的目录 - 采用轮换策略：在 sdkName-1 和 sdkName-2 之间切换
         */
        public File getNextVersionDirectory() {
            String currentVersionPath = getCurrentVersionPath();
            if (currentVersionPath == null) {
                File nextDir = new File(sdkDirectory, sdkName + "-1");
                VLog.d(TAG, "Creating SDK directory for first time: %s", nextDir.getAbsolutePath());
                return nextDir;
            }
            
            String currentDirName = new File(currentVersionPath).getName();
            String nextDirName = TextUtils.equals(sdkName + "-1", currentDirName) 
                ? sdkName + "-2" 
                : sdkName + "-1";
            
            File nextDir = new File(sdkDirectory, nextDirName);
            VLog.d(TAG, "Rotating SDK directory: %s -> %s", currentDirName, nextDirName);
            return nextDir;
        }
        
        /**
         * 获取当前版本路径
         */
        public String getCurrentVersionPath() {
            return preferences.getString("current", null);
        }
        
        /**
         * 获取SDK名称
         */
        public String getSdkName() {
            return sdkName;
        }
        
        /**
         * 检查版本是否发生变化
         */
        public boolean isVersionChanged() {
            return isVersionChanged;
        }
        
        /**
         * 移除旧版本
         */
        public void removePreviousVersion() {
            String previousVersionPath = preferences.getString("previous", null);
            if (previousVersionPath != null) {
                File previousFile = new File(previousVersionPath);
                if (previousFile.exists()) {
                    boolean deleted = deleteRecursively(previousFile);
                    if (!deleted) {
                        VLog.w(TAG, "Failed to cleanup old version: %s", previousVersionPath);
                    } else {
                        VLog.i(TAG, "Successfully cleaned up old version: %s", previousVersionPath);
                    }
                }
                preferences.putString("previous", null);
            }
        }
        
        /**
         * 更新当前版本信息
         */
        @SuppressLint({"ApplySharedPref"})
        public void updateCurrentVersion(String currentVersionPath) {
            SharedPreferences.Editor editor = preferences.edit();
            
            // 首次安装时记录首次安装时间
            if (isFirstInstall) {
                editor.putLong("firstInstallTime", installTime);
                VLog.i(TAG, "Recording first install time: %d", installTime);
            }
            
            // 版本变化时更新安装时间
            if (isVersionChanged) {
                editor.putLong("installTime", installTime);
                VLog.i(TAG, "Updating install time to: %d", installTime);
            }
            
            // 更新版本路径信息
            editor.putString("previous", getCurrentVersionPath())
                  .putString("current", currentVersionPath)
                  .putString("next", null)
                  .commit();
                  
            VLog.i(TAG, "Version info updated - current version: %s", currentVersionPath);
        }
    }
    
    //========== JSON配置存储内部类 ==========
    
    /**
     * 基于JSON文件的SharedPreferences实现 - 提供线程安全的持久化存储功能
     */
    public static class JsonPreferences implements SharedPreferences {
        
        private File jsonFile;
        private long lastModified;
        private JSONObject jsonData;
        private FileLockManager lockManager;
        
        public JsonPreferences(File file, boolean initializeAsync) {
            this.jsonData = new JSONObject();
            this.jsonFile = file;
            if (initializeAsync) {
                synchronized (this) {
                    new Thread(() -> loadDataFromFile()).start();
                }
            }
        }
        
        private void loadDataFromFile() {
            synchronized (this) {
                long fileLastModified = jsonFile.lastModified();
                if (lastModified == fileLastModified) {
                    return;
                }
                
                try {
                    File parentDir = jsonFile.getParentFile();
                    if (parentDir != null) {
                        parentDir.mkdirs();
                    }
                    
                    String fileContent = readFileToString(jsonFile);
                    if (TextUtils.isEmpty(fileContent)) {
                        jsonData = new JSONObject();
                    } else {
                        jsonData = new JSONObject(fileContent);
                    }
                    lastModified = fileLastModified;
                } catch (Exception e) {
                    VLog.e(TAG, "Failed to load JSON data from file", e);
                    if (jsonData == null) {
                        jsonData = new JSONObject();
                        lastModified = fileLastModified;
                    }
                }
            }
        }
        
        private void writeJsonToFile(File file, JSONObject jsonObject) {
            File tempFile = new File(file.getParentFile(), file.getName() + ".tmp");
            try {
                File parentDir = file.getParentFile();
                if (parentDir != null) {
                    parentDir.mkdirs();
                }
                
                try (FileWriter fileWriter = new FileWriter(tempFile)) {
                    fileWriter.write(jsonObject.toString());
                }
                tempFile.renameTo(file);
            } catch (Exception e) {
                VLog.e(TAG, "Failed to write JSON data to file", e);
            }
        }
        
        private String readFileToString(File file) throws IOException {
            if (!file.exists()) {
                return null;
            }
            
            try (FileReader fileReader = new FileReader(file)) {
                StringBuilder sb = new StringBuilder();
                char[] buffer = new char[1024];
                int bytesRead;
                while ((bytesRead = fileReader.read(buffer)) != -1) {
                    sb.append(buffer, 0, bytesRead);
                }
                return sb.toString();
            }
        }
        
        public boolean putString(String key, String value) {
            return edit().putString(key, value).commit();
        }
        
        @Override
        public Map<String, ?> getAll() {
            HashMap<String, Object> map;
            synchronized (this) {
                loadDataFromFile();
                map = new HashMap<>(jsonData.length());
                Iterator<String> keys = jsonData.keys();
                while (keys.hasNext()) {
                    String key = keys.next();
                    map.put(key, jsonData.opt(key));
                }
            }
            return map;
        }
        
        @Override
        public String getString(String key, String defValue) {
            synchronized (this) {
                loadDataFromFile();
                return jsonData.optString(key, defValue);
            }
        }
        
        @Override
        public Set<String> getStringSet(String key, Set<String> defValues) {
            synchronized (this) {
                loadDataFromFile();
                JSONArray jsonArray = jsonData.optJSONArray(key);
                if (jsonArray == null) {
                    return defValues;
                }
                LinkedHashSet<String> result = new LinkedHashSet<>(jsonArray.length());
                for (int i = 0; i < jsonArray.length(); i++) {
                    result.add(jsonArray.optString(i));
                }
                return result;
            }
        }
        
        @Override
        public int getInt(String key, int defValue) {
            synchronized (this) {
                loadDataFromFile();
                return jsonData.optInt(key, defValue);
            }
        }
        
        @Override
        public long getLong(String key, long defValue) {
            synchronized (this) {
                loadDataFromFile();
                return jsonData.optLong(key, defValue);
            }
        }
        
        @Override
        public float getFloat(String key, float defValue) {
            synchronized (this) {
                loadDataFromFile();
                return (float) jsonData.optDouble(key, defValue);
            }
        }
        
        @Override
        public boolean getBoolean(String key, boolean defValue) {
            synchronized (this) {
                loadDataFromFile();
                return jsonData.optBoolean(key, defValue);
            }
        }
        
        @Override
        public boolean contains(String key) {
            loadDataFromFile();
            return jsonData.has(key);
        }
        
        @Override
        public Editor edit() {
            return new JsonEditor(this);
        }
        
        @Override
        public void registerOnSharedPreferenceChangeListener(OnSharedPreferenceChangeListener listener) {
            // 暂不实现
        }
        
        @Override
        public void unregisterOnSharedPreferenceChangeListener(OnSharedPreferenceChangeListener listener) {
            // 暂不实现
        }
        
        private boolean applyChanges(Map<String, Object> changes, Set<String> removes, boolean clearAll) {
            synchronized (this) {
                loadDataFromFile();
                JSONObject newData = clearAll ? new JSONObject() : new JSONObject(getAll());
                
                try {
                    for (String key : changes.keySet()) {
                        Object value = changes.get(key);
                        if (value instanceof Set) {
                            newData.put(key, new JSONArray(((Set<?>) value).toArray()));
                        } else {
                            newData.put(key, value);
                        }
                    }
                    
                    for (String key : removes) {
                        newData.remove(key);
                    }
                } catch (JSONException e) {
                    VLog.e(TAG, "Failed to apply JSON changes", e);
                }
                
                writeJsonToFile(jsonFile, newData);
                lastModified = jsonFile.lastModified();
                jsonData = newData;
                return true;
            }
        }
        
        /**
         * JSON编辑器内部类
         */
        public class JsonEditor implements Editor {
            
            private Map<String, Object> pendingChanges = new HashMap<>();
            private Set<String> keysToRemove = new HashSet<>();
            private boolean clearAll;
            private final JsonPreferences preferences;
            
            public JsonEditor(JsonPreferences preferences) {
                this.preferences = preferences;
            }
            
            @Override
            public Editor putString(String key, String value) {
                if (value == null) {
                    keysToRemove.add(key);
                } else {
                    keysToRemove.remove(key);
                    pendingChanges.put(key, value);
                }
                return this;
            }
            
            @Override
            public Editor putStringSet(String key, Set<String> values) {
                if (values == null) {
                    keysToRemove.add(key);
                } else {
                    keysToRemove.remove(key);
                    pendingChanges.put(key, values);
                }
                return this;
            }
            
            @Override
            public Editor putInt(String key, int value) {
                keysToRemove.remove(key);
                pendingChanges.put(key, value);
                return this;
            }
            
            @Override
            public Editor putLong(String key, long value) {
                keysToRemove.remove(key);
                pendingChanges.put(key, value);
                return this;
            }
            
            @Override
            public Editor putFloat(String key, float value) {
                keysToRemove.remove(key);
                pendingChanges.put(key, value);
                return this;
            }
            
            @Override
            public Editor putBoolean(String key, boolean value) {
                keysToRemove.remove(key);
                pendingChanges.put(key, value);
                return this;
            }
            
            @Override
            public Editor remove(String key) {
                pendingChanges.remove(key);
                keysToRemove.add(key);
                return this;
            }
            
            @Override
            public Editor clear() {
                keysToRemove.addAll(pendingChanges.keySet());
                clearAll = true;
                return this;
            }
            
            @Override
            public boolean commit() {
                return preferences.applyChanges(pendingChanges, keysToRemove, clearAll);
            }
            
            @Override
            public void apply() {
                preferences.applyChanges(pendingChanges, keysToRemove, clearAll);
            }
        }
    }
    
    /**
     * 文件锁管理器 - 确保并发安全
     */
    public static class FileLockManager {
        
        private RandomAccessFile randomAccessFile;
        private FileLock fileLock;
        private AtomicInteger referenceCount = new AtomicInteger(1);
        
        public FileLockManager(File file) {
            try {
                File parentDir = file.getParentFile();
                if (parentDir != null && !parentDir.exists()) {
                    parentDir.mkdirs();
                }
                randomAccessFile = new RandomAccessFile(file, "rw");
                fileLock = randomAccessFile.getChannel().lock();
            } catch (Exception e) {
                VLog.e(TAG, "Failed to create file lock", e);
            }
        }
        
        public static FileLockManager createForFile(File file) {
            return new FileLockManager(file);
        }
        
        public void incrementReference() {
            referenceCount.addAndGet(1);
        }
        
        public boolean decrementAndClose() {
            if (referenceCount.decrementAndGet() > 0) {
                return false;
            }
            try {
                if (fileLock != null) {
                    fileLock.release();
                }
            } catch (Exception e) {
                VLog.e(TAG, "Failed to release file lock", e);
            }
            try {
                if (randomAccessFile != null) {
                    randomAccessFile.close();
                }
                return true;
            } catch (Exception e) {
                VLog.e(TAG, "Failed to close random access file", e);
                return true;
            }
        }
    }
} 