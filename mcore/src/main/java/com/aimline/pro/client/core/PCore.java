package com.aimline.pro.client.core;

import android.accounts.Account;
import android.annotation.SuppressLint;
import android.app.Application;
import android.content.Context;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.os.Bundle;
import android.text.TextUtils;

import com.aimline.pro.BuildConfig;
import com.aimline.pro.client.ProNEngine;
import com.aimline.pro.client.core.mc.MCore;
import com.aimline.pro.client.core.mc.PluginManagerWrapper;
import com.aimline.pro.client.core.wx.WCore;
import com.aimline.pro.client.env.Constants;
import com.aimline.pro.client.hook.ActivityManagerStub;
import com.aimline.pro.client.hook.ActivityTaskManagerStub;
import com.aimline.pro.client.hook.HCallbackStub;
import com.aimline.pro.helper.utils.ProcessUtils;
import com.aimline.pro.helper.utils.VLog;
import com.aimline.pro.server.keeplive.KeepAliveService;


import java.util.ArrayList;
import java.util.HashMap;

import mirror.android.app.ActivityThread;


public class PCore {
    private static final String TAG = PCore.class.getSimpleName();
    @SuppressLint("StaticFieldLeak")
    private static PCore gCore = new PCore();

    /**
     * Client Package Manager
     */
    private PackageManager unHookPackageManager_old;// 这两个感觉都没影响
    /**
     * Host package name
     */
    private String hostPkgName;
    /**
     * ActivityThread instance
     */
    private Object mainThread;
    private Context context;
    /**
     * Main ProcessName
     */
    private String mainProcessName;
    /**
     * Real Process Name
     */
    private String processName;
    private ProcessType processType = ProcessType.Main;


    private boolean isStartUp;
    private PackageInfo mHostPkgInfo;
    private SettingConfig mConfig;
    private AppCallback mAppCallback;
    private Bundle mInitBundle; // my
    private VirtualEngineCallback mVirtualEngineCallback; // my

    private MainCallback mMainCallback;

    public enum EngineType {
        ma_etype,
        waxmoon_etype
    }

    public EngineType mEngineType;

    private PCore() {
    }

    public static SettingConfig getConfig() {
        return get().mConfig;
    }

    public static PCore get() {
        return gCore;
    }

    public static PackageManager getPM() {
        return get().getPackageManager();
    }

    public ApplicationInfo getHostApplicationInfo() {
        return mHostPkgInfo.applicationInfo;
    }

    public Context getContext() {
        return context;
    }

    public PackageManager getPackageManager() {
        return context.getPackageManager();
    }

    public String getHostPkg() {
        return hostPkgName;
    }

    public PackageManager getUnHookPackageManager_old() {
        return unHookPackageManager_old;
    }

    public void setInitBundle(Bundle bundle) { // my
        mInitBundle = bundle;
    }

    public Bundle getInitBundle() { // my
        return mInitBundle;
    }

    public boolean isVirtualEngineCallbackEmpty() { // my
        return mVirtualEngineCallback == null;
    }

    public void setVirtualEngineCallback(VirtualEngineCallback callback) { // my
        this.mVirtualEngineCallback = callback;
    }

    public VirtualEngineCallback getVirtualEngineCallback() { // my
        return mVirtualEngineCallback == null ? VirtualEngineCallback.EMPTY : mVirtualEngineCallback;
    }

    public AppCallback getAppCallback() {
        return mAppCallback == null ? AppCallback.EMPTY : mAppCallback;
    }

    public boolean isAppCallbackEmpty() { // my
        return mAppCallback == null;
    }

    public void setAppCallback(AppCallback callback) {
        this.mAppCallback = callback;
        if (isMeta()) {
            //
        } else if (isMA()) {
            // 在 HCallbackStub中触发
        } else if (isWXMoon()) {
            WCore.get().setAppCallback(callback);
        }
    }

    public MainCallback getMainCallback() {
        return mMainCallback == null ? MainCallback.EMPTY : mMainCallback;
    }

    public boolean isMainCallbackEmpty() { // my
        return mMainCallback == null;
    }

    public void setMainCallback(MainCallback callback) {
        this.mMainCallback = callback;
    }

    public static Object mainThread() {
        if (BuildConfig.DEBUG) {
            if (get().isMainProcess()) {
                throw new RuntimeException("get ActivityThread on Main Process.");
            }
        }
        return get().mainThread;
    }

    /**
     * @return the <em>actual</em> process name
     */
    public String getProcessName() {
        return processName;
    }

    public int getGmsState() {
        if (isMeta()) {
            return 0;
        } else if (isMA()) {
            return PluginManagerWrapper.getInstance().getGmsState();
        } else if (isWXMoon()) {
            return 1;
        }
        return 0;
    }

    public boolean setGmsState(int state) {
        if (isMeta()) {
            return false;
        } else if (isMA()) {
            return PluginManagerWrapper.getInstance().setGmsState(state);
        } else if (isWXMoon()) {
            return false;
        }
        return false;
    }

    public HashMap<String, ArrayList<Account>> getAccountsByConfig(int userId, String accountType, String strFlag) {
        if (isMeta()) {
            return new HashMap<>();
        } else if (isMA()) {
            return PluginManagerWrapper.getInstance().getAccountsByConfig(userId, accountType, strFlag);
        } else if (isWXMoon()) {
            return new HashMap<>();
        }
        return new HashMap<>();
    }

    public boolean isWXMoon() {
        return mEngineType == EngineType.waxmoon_etype;
    }

    public boolean isMeta() {
        return false;
    }

    public boolean isMA() {
        return mEngineType == EngineType.ma_etype;
    }

    public void setEngineType(EngineType engineType) {
        mEngineType = engineType;
    }

    public void startup(Application application, Context context, SettingConfig config) throws Throwable {
        if (!isStartUp) {
            // va模拟
            mConfig = config; // 这个要放前面

            // bypass hidden api enforcement policy，
            // android16中MCore.get中调用pmw.attachBaseContext会触发hide api,所以放前面
            ProNEngine.bypassHiddenAPIEnforcementPolicyIfNeeded();
            if (isMeta()) {
                //
            } else if (isWXMoon()) {
                WCore.get().startup(application, context);
            } else if (isMA()) {
                MCore.get().startup(application, context);
            }

            String packageName = config.getHostPackageName();

            this.context = context;
            unHookPackageManager_old = context.getPackageManager();
            mHostPkgInfo = unHookPackageManager_old.getPackageInfo(packageName, PackageManager.GET_GIDS);
            detectProcessType();
            if (isVAppProcess()) {
                mainThread = ActivityThread.currentActivityThread.call();
            }

            isStartUp = true;
        }
    }

    public void initialize(VirtualInitializer initializer) {
        if (initializer == null) {
            throw new IllegalStateException("Initializer = NULL");
        }
        if (isMeta()) {
            //
        } else if (isMA()) {
            MCore.get().initialize();
        } else if (isWXMoon()) {
            WCore.get().initialize();
        }

        switch (processType) {
            case Main:
                initializer.onMainProcess();
                break;
            case VAppClient:
//                if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
                //SandXposed.init();
//                }
                if (isMA()) {
                    HCallbackStub.getDefault().inject();
                }

                // 全部引擎使用，因为要拦截Integrity
                new ActivityManagerStub().inject();
                new ActivityTaskManagerStub().inject();
               // new PermissionManagerStub().inject();


                initializer.onVirtualProcess();
                break;
            case Server:
                initializer.onServerProcess();
                break;
        }
    }


    public interface IAppLaunchCallback {
        void onLaunch(String pkgName, int userId, int result, String strError);
    }

    public void launchApp(int userId, int sandboxType, String pkgName, IAppLaunchCallback callback) {
        if (isMeta()) {
            //
        } else if (isMA()) {
            MCore.get().launchApp(userId, sandboxType, pkgName, callback);
        } else if (isWXMoon()) {
            WCore.get().launchApp(userId, pkgName, callback);
        }
    }

    public int fakeDeviceInfo(int userId, int argInt) {
        if (isMeta()) {
            //
        } else if (isMA()) {
            return MCore.get().fakeDeviceInfo(userId, argInt);
        } else if (isWXMoon()) {

        }
        return 0;
    }

    public void waitForEngine() {
        if (isMeta()) {
            KeepAliveService.init(getContext());
        } else if (isMA()) {
            MCore.get().waitForEngine();
        } else if (isWXMoon()) {
            //
        }
    }

    public void forceStopPackage(int userId, String packageName) {
        if (isMeta()) {
            //
        } else if (isMA()) {
            MCore.get().forceStopPackage(userId, packageName);
        } else if (isWXMoon()) {
            WCore.get().forceStopPackage(userId, packageName);
        }
    }

    public boolean isAppInstalled(String packageName) {
        return isAppInstalled(0, packageName);
    }

    public boolean isAppInstalled(int userId, String packageName) {
        if (isMeta()) {
            return false;
        } else if (isMA()) {
            return MCore.get().isAppInstalled(userId, packageName);
        } else if (isWXMoon()) {
            return WCore.get().isAppInstalled(userId, packageName);
        }

        return false;
    }

    public PackageInfo getPackageInfo(int userId, String packageName, int flags) {
        if (isMeta()) {
            return null;
        } else if (isMA()) {
            return MCore.get().getPackageInfo(userId, packageName, flags);
        } else if (isWXMoon()) {
            return WCore.get().getPackageInfo(userId, packageName, flags);
        }
        return null;
    }

    public ApplicationInfo getApplicationInfo(int userId, String pkgName, int flags) {
        if (isMeta()) {
            //
        } else if (isMA()) {
            return MCore.get().getApplicationInfo(userId, pkgName, flags);
        } else if (isWXMoon()) {
            return WCore.get().getApplicationInfo(userId, pkgName, flags); // 它的userId为 1
        }
        return null;
    }

    public int installPackage(int userId, String packageName, int flags) {
        if (isMeta()) {
            //
        } else if (isMA()) {
            return MCore.get().installPackage(userId, packageName, -2147418110);
        } else if (isWXMoon()) {
            return WCore.get().installPackage(userId, packageName, flags);
        }
        return 0;
    }

    public boolean uninstallPackage(int userId, String packageName, int flags) {
        if (isMeta()) {
            //
        } else if (isMA()) {
            int DELETE_ALL_USERS = 0x00010000;
            return MCore.get().uninstallPackage(userId, packageName, DELETE_ALL_USERS);
        } else if (isWXMoon()) {
            return WCore.get().uninstallPackage(userId, packageName, flags);
        }
        return false;
    }

    private void detectProcessType() {
        // Host package name
        hostPkgName = context.getApplicationInfo().packageName;
        // Main process name, 宿主进程名，如 com.code.seconding
        mainProcessName = context.getApplicationInfo().processName;
        // Current process name
        processName = getCurrentProcessName(context);
        if (isMeta()) {
            //
        } else if (isMA()) {
            if (processName.equals(mainProcessName)) {
                processType = ProcessType.Main;
            } else if (processName.endsWith(Constants.SERVER_PROCESS_NAME)) {
                processType = ProcessType.Server;
            } else if (processName.contains(Constants.VAPP_PROCESS_NAME)) {
                processType = ProcessType.VAppClient;
            } else {
                processType = ProcessType.VAppClient;
            }
        } else if (isWXMoon()) {
            if (processName.equals(mainProcessName)) {
                processType = ProcessType.Main;
            } else if (processName.endsWith(Constants.WX_SERVER_PROCESS_NAME)) {
                processType = ProcessType.Server;
            } else {
                processType = ProcessType.VAppClient;
            }
        }

        VLog.e(TAG, "detectProcessType processName:", processName, " processType:", processType);
    }

    public boolean isOutsideInstalled(String packageName) {
        if (packageName == null) {
            return false;
        }
        try {
            return unHookPackageManager_old.getApplicationInfo(packageName, 0) != null;
        } catch (PackageManager.NameNotFoundException e) {
            // Ignore
        }
        return false;
    }

    /**
     * @return If the current process is used to VA.
     */
    public boolean isVAppProcess() {
        return ProcessType.VAppClient == processType;
    }

    /**
     * @return If the current process is the main.
     */
    public boolean isMainProcess() {
        return ProcessType.Main == processType;
    }

    public boolean isServerProcess() {
        return ProcessType.Server == processType;
    }

    private synchronized String getCurrentProcessName(Context context) {
        if (!TextUtils.isEmpty(processName)) {
            return processName;
        }

        processName = ProcessUtils.getCurrentProcessName(context);
        return processName;
    }

    public void killAllApps() {
        if (isMeta()) {
            //
        } else if (isMA()) {
            MCore.get().killAllApps();
        } else if (isWXMoon()) {
            WCore.get().killAllApps();
        }
    }

    /**
     * Process type
     */
    private enum ProcessType {
        /**
         * Server process
         */
        Server,
        /**
         * Virtual app process
         */
        VAppClient,
        /**
         * Main process
         */
        Main
    }

    public static abstract class VirtualInitializer {
        public void onMainProcess() {
        }

        public void onVirtualProcess() {
        }

        public void onServerProcess() {
        }
    }
}
