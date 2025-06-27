package com.hj.assistpro.norecord;

import com.google.gson.annotations.SerializedName;

import java.util.Vector;

public class ChetoBall {
    ChetoBall() {
        for (int i = 0; i < 30; i++) {
            mBalls[i] = new chetoBall();
        }
        mBallCount = 0;
    }

    public static class chetoPoint {
        @SerializedName("a")
        public double x;
        @SerializedName("b")
        public double y;
    };

    public static class chetoRect {
        @SerializedName("a")
        public double left;
        @SerializedName("b")
        public double top;
        @SerializedName("c")
        public double right;
        @SerializedName("d")
        public double bottom;
    }

    public static class chetoBall {
        @SerializedName("a0")
        public int mIndex;                                // 在 mPuck中的索引
        @SerializedName("a")
        public int mNumber;                                // 球的编号

        @SerializedName("f0")
        public double mRadius;                             // 球的半径

        @SerializedName("f")
        public Vector<chetoPoint> mPts = new Vector<>();   // 球在一次运行计算中，所有碰撞的坐标点

        @SerializedName("g")
        public int mTeamId;

    }

    public static class chetoTable {
        @SerializedName("a1")
        public boolean mIsInGame;
        @SerializedName("a2")
        public int mFlipped;
        @SerializedName("a3")
        public double mTeam1;
        @SerializedName("a4")
        public double mTeam2;
    }

    @SerializedName("a")
    public chetoBall[] mBalls = new chetoBall[30];       // 30个球的数据, 球的索引就是number
    @SerializedName("b")
    int mBallCount;
    @SerializedName("d")
    public chetoTable mTableInfo = new chetoTable();       // table相关信息
}
