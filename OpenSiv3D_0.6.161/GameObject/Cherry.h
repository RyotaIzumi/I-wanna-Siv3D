#pragma once
#include <Siv3D.hpp>
#include "HitBox.h"
#include "../Sprite/SpriteSystem.h"
#include "../Global.h"
#include "GameObject.h"
#include "CherryScript.h"
#include <variant>

namespace Iwanna {
	enum class CherryEffect {
		None,
		FadeIn,
		ScaleIn,
		FadeOut,
		ScaleOut,
	};

	class Cherry : public GameObject {
	public:
		using Behavior = std::function<void(Cherry&, int32)>;

		struct Settings {
			String textureName = U"sprCherry";
			ColorF color = Palette::White;
			Behavior behavior = nullptr;
			bool canDeleteOutOfScreen = true;
			bool canPlayerKill = true;
			double depth = DrawDepth::Cherry;
			double scale = 1.0;
			double alpha = 1.0;
			CherryEffect appearanceEffect = CherryEffect::None;
			int32 appearanceDuration = 30;
			bool canPlayerKillBeforeFullAlpha = false;
			bool manualCanPlayerKillControl = false;
			std::function<CherryCallback()> scriptFactory;
			double rotationSpeed = 0.0;
			bool updateAfterPlayer = false;
		};

	private:
		//当たり判定サイズ(半径)
		int32 hitBoxSize = 10;
		int32 age = 0;
		std::variant<Behavior, CherryCallback> behavior;
		String textureName = U"sprCherry";
		ColorF color = Palette::White;
		double scale = 1.0;
		CherryEffect appearanceEffect = CherryEffect::None;
		int32 appearanceElapsed = 0;
		int32 appearanceDuration = 1;
		double appearanceTargetScale = 1.0;
		double appearanceTargetAlpha = 1.0;
		bool canPlayerKillAtFullAlpha = true;
		bool canPlayerKillBeforeFullAlpha = false;
		bool manualCanPlayerKillControl = false;
		bool canDeleteOutOfScreen = true;//画面外で消去するかどうかのフラグ

		void updateAppearanceEffect();

	public:
		double speed = 0;
		double dir = 0;

		double gravity = 0.0;
		double gravityDir = 0;

		double rotationSpeed = 0.0;
		bool updateAfterPlayer = false;

		bool isDelete = false;//消去用フラグ
		bool isOutOfScreen = false;//画面外判定用フラグ

		Cherry();
		void reset(const Vec2& newPos, const Settings& settings);
		void deactivate(bool notifyDestroy = true);

		void update() override;
		void draw() const override;

		void applySettings(const Settings& settings);
		void setBehavior(const Behavior& newBehavior);
		void setVisual(const String& newTextureName, const ColorF& newColor);
		void setTextureName(const String& newTextureName);
		void setColor(const ColorF& newColor);
		void setScale(double newScale);
		void setEffect(CherryEffect effect, int32 duration = 30);
		void setAppearanceEffect(CherryEffect effect, int32 duration = 30);
		void setCanDeleteOutOfScreen(bool enabled);
		int32 getAge() const;

		void calculateSpeed();
		void checkOutOfScreen();

		void onCollision(GameObject& other) override;
	};
}
