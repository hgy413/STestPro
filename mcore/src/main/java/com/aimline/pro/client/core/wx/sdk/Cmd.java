package com.aimline.pro.client.core.wx.sdk;

import com.aimline.pro.client.core.wxUtils.RefUtils;
import com.aimline.pro.client.core.wxUtils.Singleton;

public class Cmd {
    private static final boolean DEBUG = false;
    private static final String ENGINE_CMD_CLASS = "com.core.Cmd";

    private RefUtils.MethodRef mEngineExecMethod;

    public static Cmd INSTANCE() {
        return singleton.get();
    }

    private static Singleton<Cmd> singleton = new Singleton<Cmd>() {
        @Override
        protected Cmd create() {
            return new Cmd();
        }
    };

    private Cmd() {
        Class engineCmdClass = null;
        try {
            engineCmdClass = Class.forName(ENGINE_CMD_CLASS);
        } catch (ClassNotFoundException ignore) {
        }

        if (engineCmdClass == null) {
            try {
                engineCmdClass = HackRuntime.getHackClassLoader().loadClass(ENGINE_CMD_CLASS);
            } catch (ClassNotFoundException e) {
                e.printStackTrace();
            }
        }

        mEngineExecMethod = new RefUtils.MethodRef(
                engineCmdClass,
                true, "exec",
                new Class[]{int.class, Object[].class});
    }

    public Object exec(int cmd, Object... args) {
        Object ret = mEngineExecMethod.invoke(null, cmd, args);
        return ret;
    }
}
