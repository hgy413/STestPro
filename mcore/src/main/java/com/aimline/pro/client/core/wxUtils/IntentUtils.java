package com.aimline.pro.client.core.wxUtils;

import android.content.ComponentName;
import android.content.Intent;
import android.text.TextUtils;

public class IntentUtils {
    public static String getPackage(Intent intent) {
        if (intent == null) {
            return null;
        }
        ComponentName component = intent.getComponent();
        if (component != null) {
            return component.getPackageName();
        }
        return intent.getPackage();
    }

    public static boolean isSysLauncherHome(Intent intent) {
        return intent != null && intent.getAction() != null && TextUtils.equals(intent.getAction(), Intent.ACTION_MAIN) && intent.hasCategory(Intent.CATEGORY_HOME);
    }
}
