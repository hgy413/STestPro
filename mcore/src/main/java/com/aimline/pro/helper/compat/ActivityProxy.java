package com.aimline.pro.helper.compat;

import android.app.Activity;
import android.app.ActivityThread;
import android.app.Application;
import android.app.Instrumentation;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ActivityInfo;
import android.content.res.Configuration;
import android.os.Build;
import android.os.Bundle;
import android.os.IBinder;
import android.view.Window;
import android.view.WindowManager;

import com.aimline.pro.client.PClient;
import com.aimline.pro.helper.utils.Reflect;
import com.aimline.pro.helper.utils.VLog;

import java.lang.reflect.Field;
import java.lang.reflect.Method;

public class ActivityProxy extends Activity {
    private static final String TAG = "ActivityProxy";

    private String mClassName;
    private Activity mPluginActivity;
    private Instrumentation mInstrumentation;

    private Field mToken, mIdent, mLastNonConfigurationInstances, mCurrentConfig,
            mEmbeddedID, mActivityInfo, mReferrer, mVoiceInteractor,
            mActivityConfigCallback, mAssistToken, mShareableActivityToken, mMainThread;

    public ActivityProxy(String targetClassName) {
        super();
        mClassName = targetClassName;
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        /*如果不成功,要结束此activity*/
        boolean proxySuccess = true;
        Intent intent = getIntent();

        Field mFieldInstrumentation = null;
        try {
            mFieldInstrumentation = Activity.class.getDeclaredField("mInstrumentation");
            mFieldInstrumentation.setAccessible(true);
            mInstrumentation = (Instrumentation) mFieldInstrumentation.get(this);
        } catch (Exception e) {
            proxySuccess = false;
        }

        /*创建代理Activity*/
        if (intent != null) {
            mPluginActivity = createProxyActivity(intent);
        } else {
            proxySuccess = false;
            VLog.e(TAG, "createProxyActivity failed ...");
        }

        /*调用插件onCreate生命周期*/
        if (mPluginActivity != null) {
            try {
                mInstrumentation.callActivityOnCreate(mPluginActivity, savedInstanceState);
            } catch (Exception e) {
                handleException(e);
            }
        } else {
            proxySuccess = false;
            VLog.e(TAG, "mPluginActivity empty, please check ...");
        }

        super.onCreate(savedInstanceState);
        if (!proxySuccess) {
            handleException(null);/*结束此activity,以防止黑屏出现*/
        }
    }

    @Override
    protected void onNewIntent(Intent intent) {
        if (mPluginActivity != null) {
            try {
                mInstrumentation.callActivityOnNewIntent(mPluginActivity, intent);
            } catch (Exception e) {
                handleException(e);
            }
        }
        super.onNewIntent(intent);
    }

    @Override
    protected void onStart() {
        if (mPluginActivity != null) {
            try {
                mInstrumentation.callActivityOnStart(mPluginActivity);
            } catch (Exception e) {
                handleException(e);
            }
        }
        super.onStart();
    }

    @Override
    protected void onRestart() {
        if (mPluginActivity != null) {
            try {
                mInstrumentation.callActivityOnRestart(mPluginActivity);
            } catch (Exception e) {
                handleException(e);
            }
        }
        super.onRestart();
    }

    @Override
    protected void onResume() {
        if (mPluginActivity != null) {
            try {
                mInstrumentation.callActivityOnResume(mPluginActivity);
            } catch (Exception e) {
                handleException(e);
            }
        }
        super.onResume();
    }

    @Override
    protected void onPostResume() {
        super.onPostResume();
    }

    @Override
    protected void onPause() {
        if (mPluginActivity != null) {
            try {
                mInstrumentation.callActivityOnPause(mPluginActivity);
            } catch (Exception e) {
                handleException(e);
            }
        }
        super.onPause();
    }

    @Override
    protected void onStop() {
        if (mPluginActivity != null) {
            try {
                mInstrumentation.callActivityOnStop(mPluginActivity);
            } catch (Exception e) {
                handleException(e);
            }
        }
        super.onStop();
    }

    @Override
    protected void onDestroy() {
        if (mPluginActivity != null) {
            try {
                mInstrumentation.callActivityOnDestroy(mPluginActivity);
            } catch (Exception e) {
                handleException(e);
            }
        }
        super.onDestroy();
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        try {
            Reflect.on(mPluginActivity).call("onActivityResult", requestCode, resultCode, data);
        } catch (Throwable e) {
            // Ignored.
        }
        super.onActivityResult(requestCode, resultCode, data);
    }

    private void handleException(Exception e) {
        if (e != null) {
            VLog.e(TAG, "handleException", e);
        }
        finish();
    }

    @Override
    protected void onSaveInstanceState(Bundle outState) {
        try {
            mInstrumentation.callActivityOnSaveInstanceState(mPluginActivity, outState);
        } catch (Exception e) {
            handleException(e);
        }
        super.onSaveInstanceState(outState);
    }

    @Override
    protected void onRestoreInstanceState(Bundle savedInstanceState) {
        try {
            mInstrumentation.callActivityOnRestoreInstanceState(mPluginActivity, savedInstanceState);
        } catch (Exception e) {
            handleException(e);
        }
        super.onRestoreInstanceState(savedInstanceState);
    }

    private Activity createProxyActivity(Intent customIntent) {
        Activity activity;
        ClassLoader classLoader = PClient.get().getClassLoader();
        VLog.e(TAG, "classLoader:", PClient.get().getClassLoader());

        try {
            activity = mInstrumentation.newActivity(classLoader, mClassName, customIntent);
            customIntent.setExtrasClassLoader(classLoader);

            Method attachMethod = reflectAttachMethod();
            invokeAttachMethod(activity, attachMethod, customIntent);

            /*绑定Window,以使插件窗口能刷新*/
            Window window = getWindow();
            WindowManager windowManager = getWindowManager();
            Field windowField = Activity.class.getDeclaredField("mWindow");
            windowField.setAccessible(true);
            windowField.set(activity, window);

            Field windowManagerField = Activity.class.getDeclaredField("mWindowManager");
            windowManagerField.setAccessible(true);
            windowManagerField.set(activity, windowManager);
            return activity;
        } catch (Exception e) {
            VLog.e(TAG, e);
        }
        return null;
    }

    /**
     * final void attach(Context context, ActivityThread aThread,
     * Instrumentation instr, IBinder token, int ident,
     * Application application, Intent intent, ActivityInfo info,
     * CharSequence title, Activity parent, String id,
     * NonConfigurationInstances lastNonConfigurationInstances,
     * Configuration config, String referrer, IVoiceInteractor voiceInteractor)
     */
    private Method reflectAttachMethod() throws NoSuchMethodException {
        Method attachMethod = null;

        Class<?> NonConfigurationInstances = null;
        try {
            NonConfigurationInstances = Class.forName("android.app.Activity$NonConfigurationInstances");
        } catch (ClassNotFoundException e) {
            e.printStackTrace();
        }
        Class<?> IVoiceInteractor = null;
        try {
            IVoiceInteractor = Class.forName("com.android.internal.app.IVoiceInteractor");
        } catch (ClassNotFoundException e) {
            e.printStackTrace();
        }
        Class<?> ActivityConfigCallback = null;
        try {
            ActivityConfigCallback = Class.forName("android.view.ViewRootImpl$ActivityConfigCallback");
        } catch (ClassNotFoundException e) {
            e.printStackTrace();
        }

        if (Build.VERSION.SDK_INT >= 31) {
            attachMethod = Activity.class.getDeclaredMethod("attach", Context.class, ActivityThread.class,
                    Instrumentation.class, IBinder.class, int.class, Application.class, Intent.class, ActivityInfo.class,
                    CharSequence.class, Activity.class, String.class, NonConfigurationInstances, Configuration.class, String.class, IVoiceInteractor, Window.class, ActivityConfigCallback, IBinder.class, IBinder.class);
        } else if (Build.VERSION.SDK_INT >= 29) {
            attachMethod = Activity.class.getDeclaredMethod("attach", Context.class, ActivityThread.class,
                    Instrumentation.class, IBinder.class, int.class, Application.class, Intent.class, ActivityInfo.class,
                    CharSequence.class, Activity.class, String.class, NonConfigurationInstances, Configuration.class, String.class, IVoiceInteractor, Window.class, ActivityConfigCallback, IBinder.class);
        } else if (Build.VERSION.SDK_INT >= 26) {
            attachMethod = Activity.class.getDeclaredMethod("attach", Context.class, ActivityThread.class,
                    Instrumentation.class, IBinder.class, int.class, Application.class, Intent.class, ActivityInfo.class,
                    CharSequence.class, Activity.class, String.class, NonConfigurationInstances, Configuration.class, String.class, IVoiceInteractor, Window.class, ActivityConfigCallback);
        } else if (Build.VERSION.SDK_INT >= 25) {
            attachMethod = Activity.class.getDeclaredMethod("attach", Context.class, ActivityThread.class,
                    Instrumentation.class, IBinder.class, int.class, Application.class, Intent.class, ActivityInfo.class,
                    CharSequence.class, Activity.class, String.class, NonConfigurationInstances, Configuration.class, String.class, IVoiceInteractor, Window.class);
        } else if (Build.VERSION.SDK_INT >= 22) {
            attachMethod = Activity.class.getDeclaredMethod("attach", Context.class, ActivityThread.class,
                    Instrumentation.class, IBinder.class, int.class, Application.class, Intent.class, ActivityInfo.class,
                    CharSequence.class, Activity.class, String.class, NonConfigurationInstances, Configuration.class, String.class, IVoiceInteractor);
        } else if (Build.VERSION.SDK_INT == 21) {
            attachMethod = Activity.class.getDeclaredMethod("attach", Context.class, ActivityThread.class,
                    Instrumentation.class, IBinder.class, int.class, Application.class, Intent.class, ActivityInfo.class,
                    CharSequence.class, Activity.class, String.class, NonConfigurationInstances, Configuration.class, IVoiceInteractor);
        }

        attachMethod.setAccessible(true);
        return attachMethod;
    }

    private void reflectActivityField() throws NoSuchFieldException {
        mToken = Activity.class.getDeclaredField("mToken");
        mToken.setAccessible(true);

        mMainThread = Activity.class.getDeclaredField("mMainThread");
        mMainThread.setAccessible(true);

        mIdent = Activity.class.getDeclaredField("mIdent");
        mIdent.setAccessible(true);

        mLastNonConfigurationInstances = Activity.class.getDeclaredField("mLastNonConfigurationInstances");
        mLastNonConfigurationInstances.setAccessible(true);

        mCurrentConfig = Activity.class.getDeclaredField("mCurrentConfig");
        mCurrentConfig.setAccessible(true);

        mEmbeddedID = Activity.class.getDeclaredField("mEmbeddedID");
        mEmbeddedID.setAccessible(true);

        mActivityInfo = Activity.class.getDeclaredField("mActivityInfo");
        mActivityInfo.setAccessible(true);

        if (Build.VERSION.SDK_INT >= 22) {
            mReferrer = Activity.class.getDeclaredField("mReferrer");
            mReferrer.setAccessible(true);
        }

        if (Build.VERSION.SDK_INT >= 21) {
            try {
                mVoiceInteractor = Activity.class.getDeclaredField("mVoiceInteractor");
                mVoiceInteractor.setAccessible(true);
            } catch (Throwable ignore) {
                //
            }
        }

        if (Build.VERSION.SDK_INT >= 24) {
            try {
                Class cls = Class.forName("com.android.internal.policy.PhoneWindow");
                mActivityConfigCallback = cls.getDeclaredField("mActivityConfigCallback");
                mActivityConfigCallback.setAccessible(true);
            } catch (Throwable e) {
                //
            }
        }

        if (Build.VERSION.SDK_INT >= 29) {
            try {
                mAssistToken = Activity.class.getDeclaredField("mAssistToken");
                mAssistToken.setAccessible(true);
            } catch (Throwable e) {
                //
            }
        }

        if (Build.VERSION.SDK_INT >= 31) {
            try {
                mShareableActivityToken = Activity.class.getDeclaredField("mShareableActivityToken");
                mShareableActivityToken.setAccessible(true);
            } catch (Throwable e) {
                //
            }
        }
    }

    private void invokeAttachMethod(Activity activity, Method attachMethod, Intent intent) throws Exception {
        /*要首先调用此函数*/
        reflectActivityField();

        ActivityInfo activityInfo = (ActivityInfo) mActivityInfo.get(this);
        activityInfo.name = mClassName;
        IBinder token = (IBinder) mToken.get(this);
        int ident = (Integer) mIdent.get(this);
        String embeddedID = (String) mEmbeddedID.get(this);
        CharSequence title = getTitle();
        Activity parent = getParent();
        Object activityThread = mMainThread.get(this);
        Application application = PClient.get().getCurrentApplication();

        if (Build.VERSION.SDK_INT >= 31) {
            Object activityConfigCallback = null;
            if (mActivityConfigCallback != null) {
                activityConfigCallback = mActivityConfigCallback.get(getWindow());
            }
            Object voiceInteractor = null;
            if (mVoiceInteractor != null) {
                voiceInteractor = mVoiceInteractor.get(this);
            }
            Object assistToken = null;
            if (mAssistToken != null) {
                assistToken = mAssistToken.get(this);
            }
            Object shareableActivityToken = null;
            if (mShareableActivityToken != null) {
                shareableActivityToken = mShareableActivityToken.get(this);
            }
            attachMethod.invoke(activity, application.getBaseContext(), activityThread, mInstrumentation,
                    token, ident, application, intent, activityInfo, title, parent, embeddedID,
                    mLastNonConfigurationInstances.get(this), mCurrentConfig.get(this), mReferrer.get(this), voiceInteractor, getWindow(), activityConfigCallback, assistToken, shareableActivityToken);
        } else if (Build.VERSION.SDK_INT >= 29) {
            Object activityConfigCallback = null;
            if (mActivityConfigCallback != null) {
                activityConfigCallback = mActivityConfigCallback.get(getWindow());
            }
            Object voiceInteractor = null;
            if (mVoiceInteractor != null) {
                voiceInteractor = mVoiceInteractor.get(this);
            }
            Object assistToken = null;
            if (mAssistToken != null) {
                assistToken = mAssistToken.get(this);
            }
            attachMethod.invoke(activity, application.getBaseContext(), activityThread, mInstrumentation,
                    token, ident, application, intent, activityInfo, title, parent, embeddedID,
                    mLastNonConfigurationInstances.get(this), mCurrentConfig.get(this), mReferrer.get(this), voiceInteractor, getWindow(), activityConfigCallback, assistToken);
        } else if (Build.VERSION.SDK_INT >= 26) {
            Object activityConfigCallback = mActivityConfigCallback.get(getWindow());
            attachMethod.invoke(activity, application.getBaseContext(), activityThread, mInstrumentation,
                    token, ident, application, intent, activityInfo, title, parent, embeddedID,
                    mLastNonConfigurationInstances.get(this), mCurrentConfig.get(this), mReferrer.get(this), mVoiceInteractor.get(this), getWindow(), activityConfigCallback);
        } else if (Build.VERSION.SDK_INT >= 25) {
            attachMethod.invoke(activity, application.getBaseContext(), activityThread, mInstrumentation,
                    token, ident, application, intent, activityInfo, title, parent, embeddedID,
                    mLastNonConfigurationInstances.get(this), mCurrentConfig.get(this), mReferrer.get(this), mVoiceInteractor.get(this), getWindow());
        } else if (Build.VERSION.SDK_INT >= 22) {
            attachMethod.invoke(activity, application.getBaseContext(), activityThread, mInstrumentation,
                    token, ident, application, intent, activityInfo, title, parent, embeddedID,
                    mLastNonConfigurationInstances.get(this), mCurrentConfig.get(this), mReferrer.get(this), mVoiceInteractor.get(this));
        } else if (Build.VERSION.SDK_INT == 21) {
            attachMethod.invoke(activity, application.getBaseContext(), activityThread, mInstrumentation,
                    token, ident, application, intent, activityInfo, title, parent, embeddedID,
                    mLastNonConfigurationInstances.get(this), mCurrentConfig.get(this), mVoiceInteractor.get(this));
        }
    }
}
