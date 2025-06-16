package com.aimline.pro.helper.utils;

import android.os.Bundle;
import android.util.Log;

import com.aimline.pro.BuildConfig;

import java.util.Set;

/**
 * @author Lody
 */
public class VLog {

    public static boolean OPEN_LOG = BuildConfig.DEBUG;
    private static final String TAG = "CKing";

    public static void v(String obj, String format, Object... args) {
        if (OPEN_LOG) {
            Log.v(TAG, obj + ": " +  createMessage(format, args));
        }
    }

    public static void d(String obj, String format, Object... args) {
        if (OPEN_LOG) {
            Log.d(TAG, obj + ": " +  createMessage(format, args));
        }
    }

    public static void i(String obj, String format, Object... args) {
        if (OPEN_LOG) {
            Log.i(TAG, obj + ": " +  createMessage(format, args));
        }
    }


    public static void w(String obj, String format, Object... args) {
        if (OPEN_LOG) {
            Log.w(TAG, obj + ": " +  createMessage(format, args));
        }
    }

    public static void e(String obj, Object... args) {
        if (OPEN_LOG) {
            String strFormat = "";
            for (int i = 0; i < args.length; i++) {
                strFormat += args[i];
            }
            Log.e(TAG, obj + ": " + strFormat);
        }
    }

    public static void e(String obj, String msg, Throwable tr) {
        if (OPEN_LOG) {
            Log.e(TAG, obj + ": " + msg + '\n' + getStackTraceString(tr));
        }
    }

    public static void e(String obj, Throwable tr) {
        if (OPEN_LOG) {
            Log.e(TAG, obj + ": " + '\n' + getStackTraceString(tr));
        }
    }

    public static String getStackTraceString(Throwable tr) {
        return Log.getStackTraceString(tr);
    }

    private static String createMessage(String messageFormat, Object... args) {
        try {
            return args == null
                    || args.length == 0 ? messageFormat : String.format(messageFormat, args);
        } catch (Exception e) {
            e.printStackTrace();
            return messageFormat;
        }
    }


}
