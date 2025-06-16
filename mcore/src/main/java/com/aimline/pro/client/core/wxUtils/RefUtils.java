package com.aimline.pro.client.core.wxUtils;

import java.lang.reflect.Field;
import java.lang.reflect.Method;

public class RefUtils {
    public static Field getField(Class<?> targetClass, boolean isStatic, String fieldName) {
        if (targetClass != null && fieldName != null) {
            try {
                return targetClass.getDeclaredField(fieldName);
            } catch (NoSuchFieldException ignored) {
            }
        }
        return null;
    }

    public static Method getMethod(Class<?> targetClass, boolean isStatic, String methodName, Class<?>[] parameterTypes) {
        if (targetClass != null && methodName != null) {
            try {
                return targetClass.getDeclaredMethod(methodName, parameterTypes);
            } catch (NoSuchMethodException ignored) {
            }
        }
        return null;
    }

    public static class FieldRef<T> {
        Field mField;
        boolean mIsStatic;

        public FieldRef(Class<?> targetClass, boolean staticFlag, String targetFieldName) {
            this.mIsStatic = staticFlag;
            Field field = RefUtils.getField(targetClass, staticFlag, targetFieldName);
            this.mField = field;
            if (field != null) {
                field.setAccessible(true);
            }
        }

        public FieldRef(String className, boolean isStatic, String fieldName) {
            try {
                this.mField = RefUtils.getField(Class.forName(className), isStatic, fieldName);
            } catch (ClassNotFoundException ignored) {
            }
            this.mIsStatic = isStatic;
            Field fieldInstance = this.mField;
            if (fieldInstance != null) {
                fieldInstance.setAccessible(true);
            }
        }

        public boolean isValid() {
            return this.mField != null;
        }

        public T get(Object obj) {
            try {
                return (T) this.mField.get(obj);
            } catch (Exception unused) {
                return null;
            }
        }

        public void set(Object targetObj, T value) {
            try {
                this.mField.set(targetObj, value);
            } catch (Exception ignored) {
            }
        }
    }

    public static class MethodRef<T> {
        Method mMethod;

        public MethodRef(String className, boolean isStatic, String methodName, Class<?>[] paramTypes) {
            try {
                this.mMethod = RefUtils.getMethod(Class.forName(className), isStatic, methodName, paramTypes);
            } catch (Exception ignored) {
            }
            Method methodInstance = this.mMethod;
            if (methodInstance != null) {
                methodInstance.setAccessible(true);
            }
        }

        public MethodRef(Class<?> targetClass, boolean staticFlag, String targetMethodName, Class<?>[] paramTypes) {
            Method method = RefUtils.getMethod(targetClass, staticFlag, targetMethodName, paramTypes);
            this.mMethod = method;
            if (method != null) {
                method.setAccessible(true);
            }
        }

        public boolean isValid() {
            return this.mMethod != null;
        }

        public T invoke(Object targetObj, Object... args) {
            try {
                return (T) this.mMethod.invoke(targetObj, args);
            } catch (Exception ignored) {
                return null;
            }
        }
    }
}
