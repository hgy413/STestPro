package com.hj.assistpro;

import android.content.Context;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;

import androidx.multidex.MultiDexApplication;

import com.aimline.pro.client.core.PCore;
import com.aimline.pro.client.stub.KeepAliveService_MainProcess;
import com.engine.a.APCallback;
import com.engine.c.APSetting;
import com.engine.f.APConfig;
import com.kongzue.dialogx.DialogX;
import com.kongzue.dialogx.style.MIUIStyle;

public class MainApp extends MultiDexApplication {
    private static final String TAG = "MainApp";

    private static volatile MainApp sApp;
    private Handler mHandler;

    public static MainApp getApp() {
        return sApp;
    }

    public void post(Runnable runable) {
        synchronized (this) {
            if (mHandler == null) {
                mHandler = new Handler(Looper.getMainLooper());
            }
            mHandler.post(runable);
        }
    }

    public void postDelayed(Runnable runable, long delayMillis) {
        synchronized (this) {
            if (mHandler == null) {
                mHandler = new Handler(Looper.getMainLooper());
            }
            mHandler.postDelayed(runable, delayMillis);
        }
    }

    public void removeCallbacks(Runnable runable) {
        synchronized (this) {
            if (mHandler != null) {
                mHandler.removeCallbacks(runable);
            }
        }
    }

    @Override
    protected void attachBaseContext(Context base) {
        super.attachBaseContext(base);
        sApp = this;
        try {
            PCore.get().setEngineType(PCore.EngineType.ma_etype);
            PCore.get().startup(this, base, new APSetting());
        } catch (Throwable e) {
            e.printStackTrace();
        }
    }

    @Override
    public void onCreate() {
        super.onCreate();
        initVBox();
    }

    private void initVBox() {
        PCore.get().initialize(new PCore.VirtualInitializer() {
            @Override
            public void onMainProcess() {
                PCore.get().waitForEngine();
                init();
            }

            @Override
            public void onVirtualProcess() {
                PCore.get().setAppCallback(new APCallback());
                Bundle bundle = PCore.get().getInitBundle();
                if (bundle != null) {
                    PCore.get().getAppCallback().invokeFromAnyWhere(bundle);
                }
            }

            @Override
            public void onServerProcess() {
                PCore.get().setVirtualEngineCallback(new APConfig());
                Bundle bundle = PCore.get().getInitBundle();
                if (bundle != null) {
                    PCore.get().getVirtualEngineCallback().invokeFromAnyWhere(bundle);
                }
            }
        });
    }

    private void init() {
        mHandler = new Handler(Looper.getMainLooper());
        DialogX.init(this);
        DialogX.globalStyle = new MIUIStyle();
        KeepAliveService_MainProcess.init(this);
    }
}
