package com.aimline.pro.client;

import android.annotation.SuppressLint;
import android.app.Activity;
import android.app.Application;
import android.content.Context;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageManager;
import android.os.Bundle;
import android.text.TextUtils;

import com.aimline.pro.client.core.AppCallback;
import com.aimline.pro.client.core.PCore;
import com.aimline.pro.client.env.VirtualRuntime;
import com.aimline.pro.helper.utils.VLog;


public class PClient {
    public static final String EBALL_PKGNAME = "com.miniclip.soccerstars";
    private static final String TAG = PClient.class.getSimpleName();

    @SuppressLint("StaticFieldLeak")
    private static final PClient gClient = new PClient();

    private Application mInitialApplication;

    public static PClient get() {
        return gClient;
    }

    public Application getCurrentApplication() {
        return mInitialApplication;
    }


    public ClassLoader getClassLoader() {
        ClassLoader classLoader = null;
        try {
            classLoader = mInitialApplication.getClassLoader();
        } catch (Exception e) {
            //
        }
        return classLoader;
    }
    
    public boolean isBindApplication = false;
    public void bindApplication(String packageName, String processName, Application app) {
        try {
            if (!TextUtils.equals(packageName, EBALL_PKGNAME)) { // 只允许游戏进程bindApplication并加载so，减少风险
                VLog.e(TAG, "no need bind packageName:", packageName);
                return;
            }
            // com.miniclip.eightballpool:adjoe 也会被注入
            if (isBindApplication) {
                VLog.e(TAG, "bindApplication already ok");
                return;
            }
            mInitialApplication = app;


            // 回调处理
            AppCallback appCallback = PCore.get().getAppCallback();
            appCallback.beforeApplicationCreate(packageName, processName, app);
            app.registerActivityLifecycleCallbacks(new Application.ActivityLifecycleCallbacks() {
                @Override
                public void onActivityCreated(Activity activity, Bundle savedInstanceState) {
                    appCallback.beforeActivityCreate(activity);
                    appCallback.afterActivityCreate(activity);
                }

                @Override
                public void onActivityStarted(Activity activity) {

                }

                @Override
                public void onActivityResumed(Activity activity) {
                    appCallback.afterActivityResume(activity);
                }

                @Override
                public void onActivityPaused(Activity activity) {
                    appCallback.afterActivityPause(activity);
                }

                @Override
                public void onActivityStopped(Activity activity) {

                }

                @Override
                public void onActivitySaveInstanceState(Activity activity, Bundle outState) {

                }

                @Override
                public void onActivityDestroyed(Activity activity) {
                    appCallback.afterActivityDestroy(activity);
                }
            });

            // 有可能加载太慢，导致registerActivityLifecycleCallbacks注册延迟，所以移到后面来
            ProNEngine.launchEngine(packageName);

            isBindApplication = true;
        } catch (Throwable e) {
            VLog.e(TAG, e.toString());
        }
    }

    private Context createPackageContext(String packageName) {
        try {
            Context hostContext = PCore.get().getContext();
            return hostContext.createPackageContext(packageName, Context.CONTEXT_INCLUDE_CODE | Context.CONTEXT_IGNORE_SECURITY);
        } catch (PackageManager.NameNotFoundException e) {
            e.printStackTrace();
            VirtualRuntime.crash(e);
        }
        throw new RuntimeException();
    }
    
    private static final class AppBindData {
        String processName;
        ApplicationInfo appInfo;
        Object info;
    }
}
