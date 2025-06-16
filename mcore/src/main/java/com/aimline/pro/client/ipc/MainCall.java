package com.aimline.pro.client.ipc;

import android.os.Bundle;

import com.aimline.pro.client.core.PCore;
import com.aimline.pro.helper.utils.VLog;

public class MainCall {
    private static final String TAG = MainCall.class.getSimpleName();

    private static String getAuthority() {
        return PCore.getConfig().getMainBinderProviderAuthority();
    }

    public static Bundle invoke(Bundle param) {
        try {
            return ProviderCall.callSafely(
                    getAuthority(),
                    "_VA_|_invoke_",
                    null,
                    param
            );
        } catch (Throwable e) {
            VLog.e(TAG, e);
        }
        return null;
    }
}
