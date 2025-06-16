package com.aimline.pro.helper.compat;

import java.util.Arrays;

/**
 * @author Lody
 */

public class ObjectsCompat {

	/**
	 * Null-safe equivalent of {@code a.equals(b)}.
	 */
	public static boolean equals(Object a, Object b) {
		return (a == null) ? (b == null) : a.equals(b);
	}

	public static int hash(Object... values) {
		return Arrays.hashCode(values);
	}
}
