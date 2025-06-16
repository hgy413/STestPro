package com.aimline.pro.client.hook;

import android.app.Application;
import android.os.Handler;
import android.os.Message;

import com.aimline.pro.base.IInjector;
import com.aimline.pro.client.PClient;
import com.aimline.pro.client.core.PCore;
import com.aimline.pro.helper.compat.BuildCompat;
import com.aimline.pro.helper.utils.AvoidRecursive;
import com.aimline.pro.helper.utils.VLog;

import mirror.android.app.ActivityThread;

public class HCallbackStub implements Handler.Callback, IInjector {
    private static final int LAUNCH_ACTIVITY;
    private static final int EXECUTE_TRANSACTION;

    static {
        LAUNCH_ACTIVITY = BuildCompat.isPie() ? -1 : ActivityThread.H.LAUNCH_ACTIVITY.get();
        EXECUTE_TRANSACTION = BuildCompat.isPie() ? ActivityThread.H.EXECUTE_TRANSACTION.get() : -1;
    }

    private static final String TAG = HCallbackStub.class.getSimpleName();
    private static final HCallbackStub sCallback = new HCallbackStub();

    private final AvoidRecursive mAvoidRecursive = new AvoidRecursive();
    private boolean mIsVAppCreated = false;

    private Handler.Callback otherCallback;

    private HCallbackStub() {
    }

    public static HCallbackStub getDefault() {
        return sCallback;
    }

    private static Handler getH() {
        return ActivityThread.mH.get(PCore.mainThread());
    }

    private static Handler.Callback getHCallback() {
        try {
            Handler handler = getH();
            return mirror.android.os.Handler.mCallback.get(handler);
        } catch (Throwable e) {
            e.printStackTrace();
        }
        return null;
    }

    @Override
    public boolean handleMessage(Message msg) {
        if (mAvoidRecursive.beginCall()) {
            try {
                if (otherCallback != null) {
                    int msgId = msg.what;
                    boolean handle = otherCallback.handleMessage(msg);
                    if (!mIsVAppCreated) {
                        if (LAUNCH_ACTIVITY == msgId) {
                            ensureAppCreated();
                        } else if (BuildCompat.isPie() && EXECUTE_TRANSACTION == msgId) {
                            ensureAppCreated();
                        }
                    }
                    return handle;
                }
            } finally {
                mAvoidRecursive.finishCall();
            }
        }
        return false;
    }

    private void ensureAppCreated() {
        Application application = ActivityThread.mInitialApplication.get(PCore.mainThread());
        if (!PCore.get().getHostPkg().equals(application.getPackageName())) {
            String packageName = application.getPackageName();
            VLog.e(TAG, "makeApplication:", packageName);
            PClient.get().bindApplication(packageName, packageName, application);
            mIsVAppCreated = true;
        }
    }

    @Override
    public void inject() {
        try {
            otherCallback = getHCallback();
            mirror.android.os.Handler.mCallback.set(getH(), this);
        } catch (Exception e) {
            VLog.e(TAG, "", e);
        }
    }

    @Override
    public boolean isEnvBad() {
        Handler.Callback callback = getHCallback();
        boolean envBad = callback != this;
        if (callback != null && envBad) {
            VLog.d(TAG, "HCallback has bad, other callback = " + callback);
        }
        return envBad;
    }

}
