package com.aimline.pro.client.core.mc;

import android.annotation.SuppressLint;
import android.app.ActivityManager.RunningAppProcessInfo;
import android.app.Application;
import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.ServiceConnection;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.os.IBinder;
import android.text.TextUtils;

import com.aimline.pro.client.PClient;
import com.aimline.pro.client.core.PCore;
import com.aimline.pro.helper.utils.VLog;

import java.io.File;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Iterator;
import java.util.List;


// 封装MACount的代码
public class MCore implements ServiceConnection {
    private static final String TAG = MCore.class.getSimpleName();

    public static String SDK_NAME = "mcore";
    public static String SDK_PATH = "sdk/mcore.jar";

    @SuppressLint("StaticFieldLeak")
    private static MCore gCore = new MCore();

    private Application mApplication;

    public static MCore get() {
        return gCore;
    }

    @Override
    public void onServiceConnected(ComponentName name, IBinder service) {

    }

    @Override
    public void onServiceDisconnected(ComponentName name) {

    }

    public void startup(Application app, Context context) {
        mApplication = app;
        
        // 初始化进程管理器
        MaSDKManager.initialize(app);
        
        // 准备SDK存储目录
        File sdkDir = new File(app.getCacheDir().getParentFile(), "sdk");
        
        // 创建统一的SDK管理器
        MaSDKManager sdkManager = MaSDKManager.createInstance(app);
        MaSDKManager.SdkVersionManager versionManager = sdkManager.getSdkVersionManager(sdkDir, SDK_NAME);
        
        // 只在主进程中执行SDK版本检查和提取
        if (MaSDKManager.isMainProcess()) {
            if (versionManager.isVersionChanged()) {
                VLog.i(TAG, "SDK version change detected, starting new version extraction");
                try (InputStream ignored = app.getAssets().open(SDK_PATH)) {
                    sdkManager.extractSdkToDirectory(versionManager);
                    VLog.i(TAG, "SDK extraction completed successfully - updated to new version");
                } catch (Throwable e) {
                    VLog.e(TAG, "Failed to extract SDK", e);
                }
            } else {
                VLog.d(TAG, "SDK version unchanged, reusing current version: %s", versionManager.getCurrentVersionPath());
            }
        } else {
            VLog.d(TAG, "Not main process, skipping SDK version check");
        }
        
        // 加载平台代码
        loadPlatform(context, versionManager.getCurrentVersionPath());
        
        // 初始化插件管理器
        PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
        pmw.attachBaseContext(app, context);
    }

    public void initialize() {
        // vmInit
        PluginManagerWrapper.getInstance().onCreate(mApplication);
        setPackageInstallerState();
        setAutoInstallState();
    }

    private void setPackageInstallerState() {
        try {
            PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
            if (((int) pmw.getPackageInstallerState()) != 1) {
                VLog.e(TAG, "setPackageInstallerState");
                pmw.setPackageInstallerState(1);
            }
        } catch (Exception e) {
            VLog.e(TAG, "", e);
        }
    }

    private void setAutoInstallState() {
        try {
            PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
            if (((int) pmw.getAutoInstallState()) != 0) {
                VLog.e(TAG, "setAutoInstallState");
                pmw.setAutoInstallState(0);
            }
        } catch (Exception e) {
            VLog.e(TAG, "", e);
        }
    }

    public void waitForEngine() {
        PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
        pmw.waitForServiceReady();
    }

    public void forceStopPackage(int userId, String packageName) {
        PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
        if (pmw != null) {
            pmw.forceStopPackage(userId, packageName);
        }
    }

    public boolean isAppInstalled(int userId, String packageName) {
        PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
        if (pmw != null) {
            PackageInfo installedPInfo = pmw.getPackageInfo(userId, packageName, PackageManager.GET_META_DATA);
            if (null != installedPInfo) {
                return true;
            }
        }
        return false;
    }

    public PackageInfo getPackageInfo(int userId, String packageName, int flags) {
        PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
        if (pmw != null) {
            return pmw.getPackageInfo(userId, packageName, flags);
        }
        return null;
    }

    public ApplicationInfo getApplicationInfo(int userId, String pkgName, int flags) {
        ApplicationInfo aif = null;
        PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
        if (pmw != null) {
            aif = pmw.getApplicationInfo(userId, pkgName, flags);
        }
        if (aif == null) {
            Application gameApp = PClient.get().getCurrentApplication();
            if (gameApp != null) {
                aif = gameApp.getApplicationInfo();
                VLog.e(TAG, "getApplicationInfo from gameApp:", aif);
            }
        }
        return aif;
    }

    public int installPackage(int userId, String packageName, int flags) {
        PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
        if (pmw != null) {
            return pmw.installPackage(userId, packageName, flags);
        }
        return -100;
    }

    public boolean uninstallPackage(int userId, String packageName, int flags) {
        PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
        if (pmw != null) {
            pmw.removePackage(userId, packageName, flags);
            return true;
        }
        return false;
    }

    public void killAllApps() {
        List<RunningAppProcessInfo> runningAppProcesses = PluginManagerWrapper.getInstance().getRunningAppProcesses(0);
        if (runningAppProcesses == null) {
            return;
        }
        PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
        for (RunningAppProcessInfo ri : runningAppProcesses) {
            if (!TextUtils.isEmpty(ri.processName)) {
                pmw.forceStopPackage(0, ri.processName);
            }
        }
    }

    private void checkIncompatiblePackage(int userId, String pkgName) {
        try {
            PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();

            List<String> curList = new ArrayList<>();
            String[] baseList = new String[]{"com.google.android.gms", "com.android.vending"};
            boolean isMatchOwner = false;
            for (String basePkg : baseList) {
                if (PCore.get().isOutsideInstalled(basePkg)) {
                    curList.add("__EXTERNAL__:" + basePkg);
                }
                if (TextUtils.equals(pkgName, basePkg)) {
                    isMatchOwner = true;
                    break;
                }
            }
            if (isMatchOwner) {
                return;
            }

            String[] newIncompatiblePackages = curList.toArray(new String[0]);
            String[] currIncompatiblePackages = pmw.getIncompatiblePackagesForPackage(userId, pkgName);
            VLog.e(TAG, pkgName + "  currIncompatiblePackages = ", Arrays.toString(currIncompatiblePackages), " newIncompatiblePackages = ", Arrays.toString(newIncompatiblePackages));
            if (!Arrays.equals(newIncompatiblePackages, currIncompatiblePackages)) {
                pmw.setIncompatiblePackagesForPackage(userId, pkgName, newIncompatiblePackages);
                VLog.e(TAG, pkgName, "  setIncompatiblePackagesForPackage = ", Arrays.toString(newIncompatiblePackages));
            }
        } catch (Exception e) {
            VLog.e(TAG, "", e);
        }
    }

    private void checkFlagAndEffective(int userId, int sandboxType, String pkgName) {
        try {
            PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
            long flags = 0;
            // 先全清 20-63位
            pmw.updatePackageCapFlag(userId, pkgName, 0xFFFFFFFFFFF00000L, true);
            if (sandboxType == 1) {
                // 288230659619553280 8 ball55.7.0可以运行
                flags = (1L << 58) + (1L << 38) + (1L << 33);
                VLog.e(TAG, "flags:", flags);
                pmw.updatePackageCapFlag(userId, pkgName, flags, false);
            } else {
                pmw.updatePackageCapFlag(userId, pkgName, flags, false);
            }
        } catch (Exception e) {
            VLog.e(TAG, "", e);
        }
    }

    private void checkSandbox(int userId, int sandboxType, String pkgName) {
        try {
            PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
            if (sandboxType != pmw.checkSandbox(userId, pkgName)) {
                pmw.setSandboxType(userId, pkgName, sandboxType);
                VLog.e(TAG, pkgName, " setSandboxType:", sandboxType);
            }
        } catch (Exception e) {
            VLog.e(TAG, "", e);
        }
    }

    public void launchApp(int userId, int sandboxType, String pkgName, PCore.IAppLaunchCallback callback) {
        try {
            PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
            pmw.waitForServiceReady();
            if (!pmw.isServiceReady()) {
                VLog.d(TAG, "start service not ready");
                pmw.addServiceConnection(MCore.get());
            }
            VLog.d(TAG, "run: pkgName = " + pkgName);
            pmw.forceStopPackage(0, pkgName);

            Intent intent = new Intent("android.intent.action.MAIN");
            intent.addCategory("android.intent.category.LAUNCHER");
            intent.setPackage(pkgName);
            intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);

            checkIncompatiblePackage(userId, pkgName);
            checkFlagAndEffective(userId, sandboxType, pkgName);
            checkSandbox(userId, sandboxType, pkgName);

            VLog.e(TAG, "startPlugin: begain start");
            int sRes = pmw.startActivity(userId, intent);
            VLog.d(TAG, "run: sRes = " + sRes);
            String endInfo = "open_app_fail";
            if (sRes == -100) {
                sRes = pmw.startActivity(userId, intent);
                VLog.e(TAG, "second run = ", sRes);
                if(sRes == 0) {
                    endInfo = "open_app_success";
                }
            } else if (sRes == 0) {
                endInfo = "open_app_success";
            } else {
                endInfo = "open_app_fail";
            }

            VLog.e(TAG, endInfo);
            if (callback != null) {
                callback.onLaunch(pkgName, 0, sRes, endInfo);
            }
        } catch (Exception e) {
            VLog.e(TAG, e.toString());
            if (callback != null) {
                callback.onLaunch(pkgName, 0, -101, e.toString());
            }
        }
    }

    // 双开助手也是只有安装时才会调一次
    public int fakeDeviceInfo(int userId, int argInt) {
        PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
        return pmw.fakeDeviceInfo(userId, argInt);
    }

    private RunningAppProcessInfo getRunningAppProcessInfo(String pkgName) {
        List<RunningAppProcessInfo> runningAppProcesses = PluginManagerWrapper.getInstance().getRunningAppProcesses(0);
        if (runningAppProcesses == null) {
            return null;
        } else {
            Iterator<RunningAppProcessInfo> iterator = runningAppProcesses.iterator();
            RunningAppProcessInfo rif;
            do {
                if (!iterator.hasNext()) {
                    return null;
                }
                rif = iterator.next();
            } while (!TextUtils.equals(rif.processName, pkgName));

            return rif;
        }
    }

    private void loadPlatform(Context context, String strPlatformFileParent) {
        try {
            String strPlatformFilePath = new File(strPlatformFileParent, "mcore.jar").getCanonicalPath();
            String strLibDir = strPlatformFileParent + "/lib";
            File libDirFile = new File(strLibDir);
            if (!libDirFile.exists() || !libDirFile.isDirectory()) {
                libDirFile.mkdirs();
            }
            HackUtil.addJarToClassLoaderList(strPlatformFilePath,
                    strPlatformFileParent,
                    strLibDir,
                    context.getClassLoader(),
                    false, true);
        } catch (Throwable e) {
            VLog.e(TAG, e.toString());
        }
    }

    public File getDataUserPackageDirectory(int userId, String packageName) {
        // /data/data/com.mcore.test/gameplugins/com.miniclip.eightballpool
        // 从路径来看，和VA一样，子目录包含了cache,code_cache,files,shared_prefs
        String strDir = "/data/data/" + PCore.get().getHostPkg() + "/gameplugins/" + packageName;
        return new File(strDir);
    }

    public File getDataAppLibDirectory(String packageName) {
        // /data/data/com.mcore.test/gameplugins/com.miniclip.eightballpool/lib
        // 8球并没有包含lib,其他app会包含
        File dataDirFile = getDataUserPackageDirectory(0, packageName);
        return new File(dataDirFile, "lib");
    }
}
