package com.aimline.pro.base;


import com.aimline.pro.helper.utils.MethodParameterUtils;

import java.lang.reflect.Method;

public class ReplaceFirstPkgMethodProxy extends StaticMethodProxy {

	public ReplaceFirstPkgMethodProxy(String name) {
		super(name);
	}

	@Override
	public boolean beforeCall(Object who, Method method, Object... args) {
		MethodParameterUtils.replaceFirstAppPkg(args);
		return super.beforeCall(who, method, args);
	}
}
