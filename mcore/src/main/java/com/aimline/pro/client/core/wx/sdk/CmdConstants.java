package com.aimline.pro.client.core.wx.sdk;

/**
 * 基于安全考虑，将来CMD每一个版本都不能相同。
 * 所以将此java文件放在工程根目录的src/main下面，方便后续自动生成
 */
public class CmdConstants {

    public static int MODE_INSTALL_ALONE = 0x01 << 0;
    public static int MODE_FORCE_INSTALL = 0x01 << 1;
    public static int MODE_INSTALL_EXISTING = 0x01 << 6;

    public static int MODE_SET_PRE_LAUNCH = 0;
    public static int MODE_CANCEL_PRE_LAUNCH = 1;

    private static final int CMD_STEP_SKIP = 1;//尽量不要超过1万,每个版本都可以改
    private static final int CMD_START_FIRST = 0;//尽量不要超过1万，每个版本必须手动改
    private static final int CMD_START_SECOND = CMD_START_FIRST + CMD_STEP_SKIP;
    private static final int CMD_START_THIRD = CMD_START_SECOND + CMD_STEP_SKIP;
    private static final int CMD_START_FORTH = CMD_START_THIRD + CMD_STEP_SKIP;


    public static final int CMD_APPLICATION_ATTACHBASE = CMD_START_FIRST + 1;
    public static final int CMD_APPLICATION_ONCREATE = CMD_START_FIRST + 2;

    public static final int CMD_PACKAGE_AVAILABLE = CMD_START_FIRST + 9;
    public static final int CMD_INSTALL_PACKAGE = CMD_START_FIRST + 10;
    public static final int CMD_UNINSTALL_PACKAGE = CMD_START_FIRST + 11;
    public static final int CMD_UPDATA_PACKAGE = CMD_START_FIRST + 12;
    public static final int CMD_REMOVE_PKG_DATA = CMD_START_FIRST + 13;
    public static final int CMD_DELETE_PKG_CACHE = CMD_START_FIRST + 14;
    public static final int CMD_KILL_PACKAGE = CMD_START_FIRST + 15;
    public static final int CMD_PACKAGE_MAYBE_VISIBLE = CMD_START_FIRST + 16;
    public static final int CMD_GET_RUNNING_APPS = CMD_START_FIRST + 17;

    public static final int CMD_GET_PACKAGE_INFO = CMD_START_SECOND + 20;
    public static final int CMD_RESOLVE_INTENT = CMD_START_SECOND + 21;
    public static final int CMD_QUERY_ACTIVITIES = CMD_START_SECOND + 22;
    public static final int CMD_GET_ACTIVITY_INFO = CMD_START_SECOND + 23;
    public static final int CMD_GET_INSTALLED_PKGS = CMD_START_SECOND + 24;
    public static final int CMD_GET_PKG_SETTINGS = CMD_START_SECOND + 25;
    public static final int CMD_GET_LAUNCHER_INTENT = CMD_START_SECOND + 26;
    public static final int CMD_GET_UNAVAILABLE_PKGS = CMD_START_SECOND + 27;
    public static final int CMD_UPDATE_PACKAGE_CONFIGS = CMD_START_SECOND + 28;

    public static final int CMD_START_PACKAGE = CMD_START_THIRD + 30;
    public static final int CMD_START_ACTIVITY = CMD_START_THIRD + 31;
    public static final int CMD_QUICK_START_ACTIVITY = CMD_START_THIRD + 32;
    public static final int CMD_UPDATE_PRE_LACUNCH_MODE = CMD_START_THIRD + 33;
    public static final int CMD_GET_PRE_LACUNCH_APPS = CMD_START_THIRD + 34;

    public static final int CMD_REGISTER_UNINSTALL_OBSERVER = CMD_START_THIRD + 40;
    public static final int CMD_UNREGISTER_UNINSTALL_OBSERVER = CMD_START_THIRD + 41;
    public static final int CMD_REGISTER_INSTALL_OBSERVER = CMD_START_THIRD + 42;
    public static final int CMD_UNREGISTER_INSTALL_OBSERVER = CMD_START_THIRD + 43;

    public static final int CMD_SET_DEVICE_INFOS = CMD_START_THIRD + 44;
    public static final int CMD_GET_DEVICE_INFOS = CMD_START_THIRD + 45;

    public static final int CMD_AGENT_JOB_SERVICE_BIND = CMD_START_THIRD + 90;
    public static final int CMD_AGENT_JOB_SERVICE_UNBIND = CMD_START_THIRD + 91;

    public static final int CMD_AGENT_PROVIDER_CALL = CMD_START_FORTH + 100;

    public static final int CMD_AGENT_INTENT_SENDER = CMD_START_FORTH + 120;

    public static final int CMD_CORE_PROVIDER_CREATE = CMD_START_FORTH + 150;
    public static final int CMD_CORE_PROVIDER_CALL = CMD_START_FORTH + 151;

    public static final int CMD_GET_ALL_USERID = CMD_START_FORTH + 160;
    public static final int CMD_PKG_ALL_USERID = CMD_START_FORTH + 161;

    public static final int CMD_ASSIST_PROVIDER_CALL = CMD_START_FORTH + 210;

    public static final int CMD_ASSIST_ACTIVITY_CALL = CMD_START_FORTH + 220;
    public static final int CMD_ASSIST_ACTIVITY_CALL2 = CMD_START_FORTH + 221;

    public static final int CMD_FILE_PROVIDER_MAKE_URI = CMD_START_FORTH + 240;

    public static final int CMD_GET_RUNTIME_PROPERTIES = CMD_START_FORTH + 300;

    public static final int CMD_REGISTER_APPLICATION_CALLBACK = CMD_START_FORTH + 400;

    //不能跟随版本改变，因为native层反射会调用
    public static final int CMD_GET_ATTRIBUTION_PARCEL = 200000;
    public static final int CMD_BINDER_CALLING_UID = 200001;

    // CMD_GET_PKG_SETTINGS Bundle key
    public static final String PKG_SET_REQUEST_ASSISTANT = "request_assistant";
    public static final String PKG_SUPPORTED_ABIS = "supported_abis";
    public static final String PKG_INSTALLED_MODE = "installed_mode";
    public static final String PKG_INSTALLER_PKG = "installer_pkg";
    public static final String PKG_VERSION_CODE = "installed_versioncode";

    /**************BEGIN TransactProvider*******************/
    public static final String TRANSACT_PROVIDER_AUTHORITY = "com.hack.server.core.TransactProvider";
    public static final String TRANSACT_PROVIDER_METHOD = "transact";
    public static final String TRANSACT_KEY_CMD = "transact_cmd";

    public static final String TRANSACT_KEY_PKG = "pkg";
    public static final String TRANSACT_KEY_SHELL_PKG = "shell_pkg";
    public static final String TRANSACT_KEY_PROCESS = "agent_process";
    public static final String TRANSACT_KEY_SPACE = "space";
    public static final String TRANSACT_KEY_INTENT = "intent";
    public static final String TRANSACT_KEY_FROM_TOKEN = "from_token";

    public static final String TRANSACT_KEY_RESULT = "ret";
    public static final String TRANSACT_KEY_OUT_INTENT = "outIntent";

    public static final String TRANSACT_KEY_AUTHORITY = "authority";

    public static final int TRANSACT_CMD_PROCESS_BINDED = 1;
    public static final int TRANSACT_CMD_OUTER_INTENT = 2;
    public static final int TRANSACT_CMD_ACQUIRE_PROVIDER = 3;
    public static final int TRANSACT_CMD_CRASH_REPORT = 4;
    /**************END TransactProvider*******************/

    /**************BEGIN RUNTIME_PROPERTIES*******************/
    public static final String RUNTIME_HACK_CLASSLOADER = "hack.runtime.classloader";
    public static final String RUNTIME_PROPERTIES = "hack.runtime.properties";
    public static final String RUNTIME_PROPERTIES_SPACE = "space";
    public static final String RUNTIME_PROPERTIES_PKG = "pkg";
    public static final String RUNTIME_PROPERTIES_PROCESS = "process";
    public static final String RUNTIME_PROPERTIES_APPID = "appId";
    /**************BEGIN RUNTIME_PROPERTIES*******************/
}
