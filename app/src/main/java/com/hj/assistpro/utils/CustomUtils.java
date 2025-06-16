package com.hj.assistpro.utils;

import android.content.Context;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.text.TextUtils;
import com.hj.assistpro.MainApp;

public class CustomUtils {
    private static final String TAG = "CustomUtils";
    public static boolean isAppInstalled(Context context, String packageName) {
        return findAppInstalled(context, packageName) != null;
    }

    public static PackageInfo findAppInstalled(Context context, String packageName) {
        Context cxt = context;
        if (context == null) {
            cxt = MainApp.getApp();
        }
        if (TextUtils.isEmpty(packageName)) {
            return null;
        }
        PackageInfo pkgInfo;
        try {
            PackageManager pm = cxt.getPackageManager();
            pkgInfo = pm.getPackageInfo(packageName, 0);
        } catch (Throwable e) {
            return null;
        }
        return pkgInfo;
    }

    public static int getGameVersionCode(Context context) {
        int verCode = 0;
        try {
            verCode = context.getPackageManager().getPackageInfo(Contants.GAME_PKGNAME, 0).versionCode;
        } catch (PackageManager.NameNotFoundException ignore) {
            //
        }
        return verCode;
    }

    public static int dip2px(Context context, float dpValue) {
        if(context == null) {
            context = MainApp.getApp();
        }
        return (int)(dpValue * context.getResources().getDisplayMetrics().density + 0.5f);
    }

}
