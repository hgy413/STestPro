-obfuscationdictionary bt-proguard.txt
-classobfuscationdictionary bt-proguard.txt
-packageobfuscationdictionary bt-proguard.txt

-dontshrink
-dontwarn

-keepattributes *Annotation*,InnerClasses,Exceptions
-keepattributes Signature,EnclosingMethod
#-keepattributes SourceFile,LineNumberTable

-keepclassmembers class * implements java.io.Serializable {*;}

-keep public class * extends android.app.Activity
-keep public class * extends android.app.Application
-keep public class * extends android.app.Service
-keep public class * extends android.content.ContentProvider

# Parcelable
-keep class * implements android.os.Parcelable {
  public static final android.os.Parcelable$Creator *;
}

-keepclassmembers class * extends android.os.Binder{
    public <methods>;
}

-keepclasseswithmembernames class * {
    native <methods>;
}
# android
-keep class android.**{
    *;
}

# Thirdparty Library
-keep class c.t.m.g.**{*;}
-keep class com.tencent.**{*;}
-keep class jonathanfinerty.once.**{public *;}

# virtual app
-keep @interface com.aimline.pro.client.hook.annotations.** {*;}

-keep @interface mirror.** {*;}
-keepclassmembers class mirror.**{
   public *;
}

-keep class com.aimline.pro.client.PClient{
    public Application getCurrentApplication();
}

-keep class com.aimline.pro.client.ProNEngine {
    public <methods>;
    private static java.lang.Object oO0OOo0o();
    private static void oO0Oo0oo();
    private static void oO000OOo(java.lang.reflect.Method, java.lang.reflect.Method);
}

-keep @interface com.aimline.pro.helper.Keep {*;}
-keep @com.aimline.pro.helper.Keep class ** {
    public <methods>;
}

-keepclasseswithmembernames class com.aimline.pro.client.hook.instruments.InstrumentationProxy {*;}

# 在interface上加@KeepAllPublic则保留全部public Field
-keepclassmembers @com.aimline.pro.helper.KeepPublicFields class *{ public <fields>;}
-keep class oO0OO0oo.** {*;}
-keep class o.** {*;}

# 基于hiddenapibypass6.1版本，只保留Helper类内部类的所有成员不被混淆
-dontwarn dalvik.system.VMRuntime
-keepclassmembers class com.aimline.pro.client.hiddenapibypass.Helper$* { *; }
-keep class sun.misc.** { *;}
-keep class com.android.**{*;}


# Google play services
-dontwarn com.google.android.**
-keep class com.google.android.** {*;}
-keep class com.android.** {*;}
-keep class com.google.android.gms.ads.** {public *;}
-keep class com.google.ads.** {public *;}
-keep class com.google.android.gms.ads.identifier.** { *; }
-keep class * extends java.util.ListResourceBundle {
    protected java.lang.Object[][] getContents();
}
-keep public class com.google.android.gms.common.internal.safeparcel.SafeParcelable {
    public static final *** NULL;
}
-keepnames @com.google.android.gms.common.annotation.KeepName class *
-keepclassmembernames class * {
    @com.google.android.gms.common.annotation.KeepName *;
}
-keepnames class * implements android.os.Parcelable {
    public static final ** CREATOR;
}

-keep public class com.google.android.gms.common.internal.safeparcel.SafeParcelable {
    public static final *** NULL;
}

-keepnames @com.google.android.gms.common.annotation.KeepName class *
-keepclassmembernames class * {
    @com.google.android.gms.common.annotation.KeepName *;
}




########## 下面两个配置节点 二选一 启用 ##########

# 使用 mapping 文件混淆部分特征
#################### start enable mapping
-keep class com.swift.sandhook.a*.**{*;}
-keep class com.swift.sandhook.b*.**{*;}
-keep class com.swift.sandhook.u*.**{*;}
-keep class com.swift.sandhook.w*.**{*;}
-keep class com.swift.sandhook.*{*;}
-keepclassmembernames class com.swift.sandhook.xposedcompat.**{*;}
-applymapping mapping.txt
#################### end enable mapping

#################### start disable mapping
#-keep class de.robv.android.xposed.*
#-keepclassmembers class de.robv.android.xposed.* {
#   *;
#}
#-keep class com.swift.sandhook.**{*;}
#################### end disable mapping
-keep class u.dont.know.what.i.am.jj.**{*;}

# 仅meta hook需要这个，不然release它会不生效，而且让BIND_INTEGRITY_SERVICE直接没了
-keep class de.**{*;}