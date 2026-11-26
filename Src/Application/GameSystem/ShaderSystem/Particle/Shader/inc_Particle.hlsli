// ============================================
// パーティクル共通定義（CS / 本体VS / トレイルVS で共有）
// ※C++ 側 GPUParticleSystem.h の GPUParticle / EmitterData と同じ並びにすること
//   （C++ 側は static_assert で並びを確かめている）
// ============================================
struct Particle
{
	float3 pos;
	float life;
	float3 vel;
	float age;
	float4 color;
	float rot;
	float rotSpeed;
	float seed;
	float _padP;
};
struct EmitterData
{
	float3 pos;
	int active;
	float3 color;
	float gravity;
	float initialSpeed;
	float spread;
	float lifeMin;
	float lifeMax;
	int mode;
	int emitTrigger;
	float size;
	int typeId;
	int textureIndex;
	float cUpward;
	float cRadial;
	float cTangent;
	float cSwirl;
	float cSphere;
	float cDrag;
	float cTurbulence;
	float cSizeGrow;
	float cSeek;
	float cWave;
	float cSpiral;
	float cConverge;
	float emitScale;
	float _pad1;
	float _pad2;
	float3 targetPos;
	float _pad3;

	float sizeBegin;
	float sizeMid;
	float sizeEnd;
	float speedRandom;
	float fadeIn;
	float fadeOut;
	float rotSpeedMin;
	float rotSpeedMax;
	float curlStrength;
	float curlScale;
	float curlSpeed;
	float velColorScale;
	float velSizeScale;
	int stretchOn;
	float stretchScale;
	int shapeType;
	float shapeRadius;
	float shapeHeight;
	int shapeSurfaceOnly;
	float _pad4;
	int formOn;
	float formSides;
	float formRound;
	float formSpike;
	float formAspect;
	float formTwist;
	float formEdge;
	float formHollow;
	int trailOn;
	float trailFade;
	float trailWidth;
	int trailMode;
	float formRotate;
	float formShear;
	float formRipple;
	float formRippleFreq;
	float formBulge;
	float formArc;
	float formDissolve;
	float formCore;
	int colorMode;
	float hueJitter;
	float satJitter;
	float valJitter;
	float sizeRandom;
	int colorKeyCount;
	int emitBase;
	int emitCount;
	float4 colorKey0;
	float4 colorKey1;
	float4 colorKey2;
	float4 colorKey3;
	int simSpace;
	float inheritVel;
	float _pad8;
	float _pad9;
	float3 emitterVel;
	float _pad10;
	float delay;
	float duration;
	int looping;
	float prewarm;
	float3 emitAxisX;
	float _padA;
	float3 emitAxisY;
	float _padB;
	float3 emitAxisZ;
	float _padC;

	// サイズ／アルファのカーブ
	int sizeCurveOn;
	float sizeCurve[8];
	int sizeCurvePointCount;
	int sizeCurveInterp;
	float _padD;
	int alphaCurveOn;
	float alphaCurve[8];
	int alphaCurvePointCount;
	int alphaCurveInterp;
	float _padE;
};

// 1粒あたりの履歴点数（C++ 側の kTrailPoints と一致させる）
#define TRAIL_POINTS 8

// 4点から Catmull-Rom 補間した値を返す
float CatmullRom8(float p0, float p1, float p2, float p3, float t)
{
	float t2 = t * t;
	float t3 = t2 * t;
	return 0.5 * ((2.0 * p1) + (-p0 + p2) * t
		+ (2.0 * p0 - 5.0 * p1 + 4.0 * p2 - p3) * t2
		+ (-p0 + 3.0 * p1 - 3.0 * p2 + p3) * t3);
}

// 最大8点のカーブを t(0〜1) で評価する（interp 0 = 線形、1 = Catmull-Rom）
float EvalCurve8(float curve[8], int count, int interp, float t)
{
	int c = clamp(count, 2, 8);
	t = saturate(t);
	float seg = t * (float) (c - 1);
	int i = clamp((int) floor(seg), 0, c - 2);
	float f = seg - (float) i;

	if (interp == 1)
	{
		int i0 = max(i - 1, 0);
		int i2 = min(i + 1, c - 1);
		int i3 = min(i + 2, c - 1);
		return CatmullRom8(curve[i0], curve[i], curve[i2], curve[i3], f);
	}
	return lerp(curve[i], curve[i + 1], f);
}

// 寿命の進み具合を 0（誕生）〜1（消滅）で返す
float LifeRatio(Particle p)
{
	float total = max(p.age + p.life, 0.0001);
	return saturate(p.age / total);
}

// 寿命の進み具合に応じたサイズ倍率を返す
float EvalSizeCurve(EmitterData e, float tNorm)
{
	if (e.sizeCurveOn != 0)
		return EvalCurve8(e.sizeCurve, e.sizeCurvePointCount, e.sizeCurveInterp, tNorm);

	// カーブ無効時は Begin / Mid / End の3点を線形補間する
	float3 keys = float3(e.sizeBegin, e.sizeMid, e.sizeEnd);
	if (dot(keys, float3(1, 1, 1)) <= 0.0001)
		keys = float3(1, 1, 1);

	return (tNorm < 0.5)
		? lerp(keys.x, keys.y, tNorm * 2.0)
		: lerp(keys.y, keys.z, (tNorm - 0.5) * 2.0);
}
