package com.aimline.pro.norecord;

import android.content.Context;

public class BallDataNative {
    public static native int setUnuseData(Context context, String strJson, String strNativeData);
    public static native String getUnuseData(double screenWidth, double screenHeight);
}
