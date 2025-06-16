package com.aimline.pro.base;

public class StaticMethodProxy extends MethodProxy {
	private final String mName;

	public StaticMethodProxy(String name) {
		this.mName = name;
	}

	@Override
	public String getMethodName() {
		return mName;
	}
}
