package com.aimline.pro.client.natives;

import android.annotation.SuppressLint;
import android.hardware.Camera;
import android.media.AudioRecord;
import android.media.MediaRecorder;
import android.os.Build;
import android.os.Parcelable;

import com.aimline.pro.client.ProNEngine;
import com.aimline.pro.helper.utils.MethodParameterUtils;
import com.aimline.pro.helper.compat.BuildCompat;

import java.lang.reflect.Method;

import dalvik.system.DexFile;

/**
 * @author Lody
 */
public class NativeMethods {

    public static Method gNativeMask;
    public static Method gNativeLoad;

    static {
        try {
            init();
        } catch (Throwable e) {
            e.printStackTrace();
        }
    }

    @SuppressLint("PrivateApi")
    private static void init() {
        try {
            gNativeMask = ProNEngine.class.getDeclaredMethod("nativeMark");
        } catch (NoSuchMethodException e) {
            e.printStackTrace();
        }

        if (BuildCompat.isR()) { // android10以前不需要使用这个
            try {
                gNativeLoad = Runtime.class.getDeclaredMethod("nativeLoad", String.class, ClassLoader.class, Class.class);
            } catch (NoSuchMethodException e) {
                e.printStackTrace();
            }
        }
    }
}
