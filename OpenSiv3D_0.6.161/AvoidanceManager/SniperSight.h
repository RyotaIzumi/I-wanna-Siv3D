#pragma once
#include "EasingMove.h"

namespace Iwanna {
	struct SniperSightStyle {
		String textureName = U"sprCherryAllWhite";
		double radius = 58.0;
		int32 circleCherryCount = 50;
		double crossSpacing = 5.0;
		double crossExtend = 10.0;
		double outerScale = 0.5;
		double crossScale = 0.2;
		double centerScale = 0.55;
		double rotationSpeed = 0.04;
		int32 rotationStartStep = 15;
		int32 appearanceStep = 15;
		int32 pulseDurationStep = 10;
		double pulseScale = 1.28;
		ColorF outerColor = ColorF{ 0.5, 0.95 };
		ColorF crossColor = ColorF{ 0.5, 0.95 };
	};

	struct SniperSight {
		int32 startStep;
		Vec2 from;
		Vec2 to;
		ColorF color;
		int32 moveSteps = 5;
		SniperSightStyle style;
		Optional<ColorF> centerColor;

		int32 currentStep = 0;
		Optional<int32> pulseStep;
		Optional<int32> fadeStart;
		int32 fadeDuration = 0;

		void fadeOut(int32 duration, int32 beginStep = -1) {
			fadeStart = beginStep < 0 ? currentStep : beginStep;
			fadeDuration = Max(duration, 0);
		}

		double opacityAt(int32 localStep) const {
			if (localStep < startStep) return 0.0;
			if (!fadeStart || localStep < *fadeStart) return 1.0;
			const int32 elapsed = localStep - *fadeStart;
			if (elapsed >= fadeDuration) return 0.0;
			return 1.0 - applyEasing(EasingMoveType::EaseInOut, double(elapsed) / fadeDuration);
		}

		void setOuterColor(const ColorF& value) { style.outerColor = value; }
		void setCrossColor(const ColorF& value) { style.crossColor = value; }
		void setCenterColor(const ColorF& value) { centerColor = value; }
		void setColors(const ColorF& outer, const ColorF& cross, const ColorF& center) {
			setOuterColor(outer);
			setCrossColor(cross);
			setCenterColor(center);
		}

		// Positive angles turn clockwise in screen coordinates.
		bool rotationEnabled = true;
		bool clockwise = true;
		double rotation = 0.0;
		int32 rotationElapsed = 0;

		void setRotationEnabled(bool enabled) { rotationEnabled = enabled; }
		void setClockwise(bool enabled) { clockwise = enabled; }
		void setAngle(double degrees) { rotation = Math::ToRadians(degrees); }
		void advanceRotation(int32 localStep);
		void update(int32 localStep) {
			currentStep = localStep;
			advanceRotation(localStep);
		}

		struct Orbit {
			Vec2 center;
			double startRadius;
			double endRadius;
			double startAngle;
			double sweep;
			EasingMoveType easing;

			Vec2 at(double progress) const {
				const double t = applyEasing(easing, progress);
				const double radius = startRadius + (endRadius - startRadius) * t;
				const double angle = startAngle + sweep * t;
				return center + Vec2{ Math::Cos(angle), Math::Sin(angle) } * radius;
			}
		};

		struct Move {
			int32 start;
			int32 duration;
			Vec2 destination;
			Optional<Orbit> orbit = none;
		};
		Array<Move> moves;

		// Append in reset(). Omit beginStep to start on arrival at the previous target.
		void moveTo(const Vec2& destination, int32 duration, int32 beginStep = -1);
		// Sweep is in degrees, positive clockwise. Easing applies to both angle and radius.
		void orbitTo(const Vec2& center, double endRadius, double sweepDegrees,
			int32 duration, int32 beginStep = -1, EasingMoveType easing = EasingMoveType::Linear);
		Vec2 positionAt(int32 localStep) const;
		int32 arrivalStep() const;

	};

	inline void SniperSight::advanceRotation(int32 localStep) {
		const int32 elapsed = Max(localStep - startStep - style.rotationStartStep, 0);
		if (rotationEnabled && elapsed > rotationElapsed) {
			rotation += (elapsed - rotationElapsed) * style.rotationSpeed * (clockwise ? 1.0 : -1.0);
		}
		rotationElapsed = elapsed;
	}

	inline int32 SniperSight::arrivalStep() const {
		return moves.isEmpty() ? startStep + Max(moveSteps, 0)
			: moves.back().start + moves.back().duration;
	}

	inline void SniperSight::moveTo(const Vec2& destination, int32 duration, int32 beginStep) {
		moves << Move{ Max(arrivalStep(), beginStep), Max(duration, 0), destination };
	}

	inline void SniperSight::orbitTo(const Vec2& center, double endRadius, double sweepDegrees,
		int32 duration, int32 beginStep, EasingMoveType easing) {
		const int32 start = Max(arrivalStep(), beginStep);
		const Vec2 offset = positionAt(start) - center;
		const Orbit orbit{ center, offset.length(), Max(0.0, endRadius),
			Atan2(offset.y, offset.x), Math::ToRadians(sweepDegrees), easing };
		moves << Move{ start, Max(duration, 0), orbit.at(1.0), orbit };
	}

	inline Vec2 SniperSight::positionAt(int32 localStep) const {
		if (localStep < startStep) return from;
		const auto interpolate = [](const Vec2& a, const Vec2& b, int32 age, int32 duration) {
			return a.lerp(b, applyEasing(EasingMoveType::EaseInOut, double(age) / duration));
		};
		if (localStep - startStep < moveSteps) {
			return interpolate(from, to, localStep - startStep, moveSteps);
		}
		Vec2 pos = to;
		for (const auto& move : moves) {
			if (localStep < move.start) break;
			if (localStep - move.start < move.duration) {
				const int32 elapsed = localStep - move.start;
				if (move.orbit) return move.orbit->at(double(elapsed) / move.duration);
				return interpolate(pos, move.destination, elapsed, move.duration);
			}
			pos = move.destination;
		}
		return pos;
	}

	template<class Emit>
	inline void forEachSightPoint(Emit&& emit, const SniperSightStyle& settings,
		const Vec2& center,
		const ColorF& centerColor,
		double sizeRate,
		int32 localStep,
		double alphaRate, int32 stopStep, Optional<double> angleOverride) {

		const double appearanceRate = Iwanna::applyEasing(
			Iwanna::EasingMoveType::EaseOut,
			localStep / static_cast<double>(Max(settings.appearanceStep, 1)));
		const double visibleRadius = settings.radius * appearanceRate * sizeRate;
		const double lineRadius = (settings.radius + settings.crossExtend) * appearanceRate * sizeRate;
		const int32 activeLocalStep = (0 <= stopStep)
			? Min(localStep, stopStep)
			: localStep;
		const int32 rotationStep = Max(activeLocalStep - settings.rotationStartStep, 0);
		const double rotation = angleOverride.value_or(rotationStep * settings.rotationSpeed);
		const auto rotate = [rotation](const Vec2& v) {
			const double c = Math::Cos(rotation);
			const double s = Math::Sin(rotation);
			return Vec2{
				v.x * c - v.y * s,
				v.x * s + v.y * c,
			};
		};

		ColorF outerColor = settings.outerColor;
		ColorF crossColor = settings.crossColor;
		ColorF visibleCenterColor = centerColor;
		outerColor.a *= alphaRate;
		crossColor.a *= alphaRate;
		visibleCenterColor.a *= alphaRate;

		for (int32 i = 0; i < settings.circleCherryCount; ++i) {
			const double angle = 6.283185307179586 * i / Max(settings.circleCherryCount, 1) + rotation;
			const Vec2 pos = center + Vec2{ Math::Cos(angle), Math::Sin(angle) } * visibleRadius;
			emit(pos, settings.outerScale, outerColor);
		}

		for (double offset = -(settings.radius + settings.crossExtend); offset <= settings.radius + settings.crossExtend; offset += settings.crossSpacing) {
			if (Abs(offset) <= settings.crossSpacing * 0.5) {
				continue;
			}

			const double visibleOffset = offset * appearanceRate * sizeRate;
			if (Abs(visibleOffset) <= lineRadius) {
				emit(center + rotate(Vec2{ visibleOffset, 0.0 }), settings.crossScale, crossColor);
				emit(center + rotate(Vec2{ 0.0, visibleOffset }), settings.crossScale, crossColor);
			}
		}

		emit(center, settings.centerScale * sizeRate, visibleCenterColor);
	}

	inline void drawSniperSightAt(const SniperSightStyle& settings,
		const Vec2& center,
		const ColorF& centerColor,
		double sizeRate,
		int32 localStep,
		double alphaRate, int32 stopStep, Optional<double> angleOverride = none) {
		const auto texture = TextureAsset(settings.textureName);
		forEachSightPoint([&](const Vec2& pos, double scale, const ColorF& color) {
			texture.scaled(scale).drawAt(pos, color);
		}, settings, center, centerColor, sizeRate, localStep, alphaRate, stopStep, angleOverride);
	}
}
