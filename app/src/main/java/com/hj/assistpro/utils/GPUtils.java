package com.hj.assistpro.utils;


import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.os.AsyncTask;

import com.aimline.pro.client.core.PCore;
import com.aimline.pro.helper.utils.VLog;
import com.hj.assistpro.MainApp;

public class GPUtils {
    private static final String TAG = "GPUtils";

    public static void initGPlay() { // initGPlay放在最前面加载
        if (PCore.get().isMA()) {//  仅双开助手开启gms安装
            installApp("com.google.android.play.games");
            installApp("com.android.vending");
            installApp("com.google.android.gms");
            installApp("com.google.android.gsf");
        }
    }

    public static void installApp(String strPkgName) {
        try {
            if (PCore.get().isAppInstalled(strPkgName)) {
                VLog.e(TAG, strPkgName + "already installed");
            } else {
                PackageInfo pkgInfo = MainApp.getApp().getPackageManager().getPackageInfo(strPkgName, 0);
                if (pkgInfo != null) {
                    AsyncTask.THREAD_POOL_EXECUTOR.execute(() -> {
                        try {
                            PCore.get().installPackage(0, strPkgName, -2147418110);
                            PackageInfo installedPInfo = PCore.get().getPackageInfo(0, strPkgName, PackageManager.GET_META_DATA);
                            if (installedPInfo != null) {
                                VLog.e(TAG,"install " + pkgInfo.packageName + " userId " + 0 + " success ");
                            } else {
                                VLog.e(TAG, "install " + pkgInfo.packageName + " userId " + 0 + " fail");
                            }
                        } catch (Exception e) {
                            //
                        }
                    });
                }
            }
        } catch (Throwable e) {
            //VLog.e(TAG, "", e);
        }
    }
}
