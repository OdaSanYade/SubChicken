#pragma once
#include "ParticleAsset.h"

template<typename E>
void ApplyAssetToEmitter(const ParticleAsset& a, E& e)
{
	// ---- 基本 ----
	e.color = { a.colorR, a.colorG, a.colorB };
	e.gravity = a.gravity;
	e.initialSpeed = a.initialSpeed;
	e.spread = a.spread;
	e.lifeMin = a.lifeMin;
	e.lifeMax = a.lifeMax;
	e.size = a.size;

	// ---- 動き（力係数）----
	e.cUpward = a.cUpward;
	e.cRadial = a.cRadial;
	e.cTangent = a.cTangent;
	e.cSwirl = a.cSwirl;
	e.cSphere = a.cSphere;
	e.cDrag = a.cDrag;
	e.cTurbulence = a.cTurbulence;
	e.cSizeGrow = a.cSizeGrow;
	e.cSeek = a.cSeek;
	e.cWave = a.cWave;
	e.cSpiral = a.cSpiral;
	e.cConverge = a.cConverge;
	e.targetPos = { a.targetX, a.targetY, a.targetZ };

	// ---- サイズ・フェード・回転・カールノイズ・速度連動 ----
	e.sizeBegin = a.sizeBegin;
	e.sizeMid = a.sizeMid;
	e.sizeEnd = a.sizeEnd;
	e.speedRandom = a.speedRandom;
	e.fadeIn = a.fadeIn;
	e.fadeOut = a.fadeOut;
	e.rotSpeedMin = a.rotSpeedMin;
	e.rotSpeedMax = a.rotSpeedMax;
	e.curlStrength = a.curlStrength;
	e.curlScale = a.curlScale;
	e.curlSpeed = a.curlSpeed;
	e.velColorScale = a.velColorScale;
	e.velSizeScale = a.velSizeScale;

	// ---- サイズ／アルファのカーブ ----
	e.sizeCurveOn = a.sizeCurveOn;
	for (int i = 0; i < ParticleAsset::kMaxCurvePoints; ++i) e.sizeCurve[i] = a.sizeCurve[i];
	e.sizeCurvePointCount = a.sizeCurvePointCount;
	e.sizeCurveInterp = a.sizeCurveInterp;
	e.alphaCurveOn = a.alphaCurveOn;
	for (int i = 0; i < ParticleAsset::kMaxCurvePoints; ++i) e.alphaCurve[i] = a.alphaCurve[i];
	e.alphaCurvePointCount = a.alphaCurvePointCount;
	e.alphaCurveInterp = a.alphaCurveInterp;

	// ---- ストレッチビルボード・発生形状 ----
	e.stretchOn = a.stretchOn;
	e.stretchScale = a.stretchScale;
	e.shapeType = a.shapeType;
	e.shapeRadius = a.shapeRadius;
	e.shapeHeight = a.shapeHeight;
	e.shapeSurfaceOnly = a.shapeSurfaceOnly;

	// ---- Form（粒そのものの形）----
	e.formOn = a.formOn;
	e.formSides = a.formSides;
	e.formRound = a.formRound;
	e.formSpike = a.formSpike;
	e.formAspect = a.formAspect;
	e.formTwist = a.formTwist;
	e.formEdge = a.formEdge;
	e.formHollow = a.formHollow;
	e.formRotate = a.formRotate;
	e.formShear = a.formShear;
	e.formRipple = a.formRipple;
	e.formRippleFreq = a.formRippleFreq;
	e.formBulge = a.formBulge;
	e.formArc = a.formArc;
	e.formDissolve = a.formDissolve;
	e.formCore = a.formCore;

	// ---- Trail（残像 / リボン）----
	e.trailOn = a.trailOn;
	e.trailFade = a.trailFade;
	e.trailWidth = a.trailWidth;
	e.trailMode = a.trailMode;

	// ---- Color（グラデーション＋ばらつき）----
	e.colorMode = a.colorMode;
	e.hueJitter = a.hueJitter;
	e.satJitter = a.satJitter;
	e.valJitter = a.valJitter;
	e.sizeRandom = a.sizeRandom;
	e.colorKeyCount = a.colorKeyCount;
	e.colorKey0 = { a.colorKeys[0],  a.colorKeys[1],  a.colorKeys[2],  a.colorKeys[3] };
	e.colorKey1 = { a.colorKeys[4],  a.colorKeys[5],  a.colorKeys[6],  a.colorKeys[7] };
	e.colorKey2 = { a.colorKeys[8],  a.colorKeys[9],  a.colorKeys[10], a.colorKeys[11] };
	e.colorKey3 = { a.colorKeys[12], a.colorKeys[13], a.colorKeys[14], a.colorKeys[15] };

	// ---- Simulation ----
	e.simSpace = a.simSpace;
	e.inheritVel = a.inheritVel;

	// ---- Timing（GPUでは読まないが、値は保持しておく）----
	e.delay = a.delay;
	e.duration = a.duration;
	e.looping = a.looping;
	e.prewarm = a.prewarm;

	// ---- パディング ----
	e._pad1 = e._pad2 = e._pad3 = e._pad4 = 0.0f;
	e._pad8 = e._pad9 = e._pad10 = 0.0f;
	e._padD = e._padE = 0.0f;
}
