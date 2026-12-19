#pragma once
#include <Siv3D.hpp>
#include "../GameObject/StockNearGameObjects.h"
#include "../GameObject/Player.h"
#include "../GameObject/Bullet.h"
#include "../GameObject/Cherry.h"
#include "../GameObject/Block.h"
#include "../GameObject/Blood.h"
#include "../GameObject/Miku.h"
#include "../Global.h"
#include "../Replay.h"
#include "EasingMove.h"
#include "Timeline.h"
#include "Chapter5/Chapter5Script.h"
#include "InstanceSystem/InstanceManager.h"

namespace Iwanna {

	struct GameObjects {
		std::shared_ptr<Player> player;
		Array<std::shared_ptr<Bullet>> bullets;
		Array<std::shared_ptr<Cherry>> cherries;
		Array<std::shared_ptr<Block>> blocks;
		Array<std::shared_ptr<Blood>> bloods;
		std::shared_ptr<Miku> miku;
	};

	struct BlockPlacement {
		String textureName = U"sprBlock";
		Vec2 gridPos = Vec2{ 0,0 };
		bool hasCollide = true;
		double depth = DrawDepth::Block;
	};

	struct ChapterSettings {
		Vec2 playerPos = Vec2{ 200,500 };
		Array<BlockPlacement> blocks;
		ColorF backgroundColor = ColorF(0.8, 1.0);
		Vec2 mikuPos = Vec2{ 704,352 };
		bool isInfiniteJumpMode = false;
		double playerDepth = DrawDepth::Player;
		double mikuDepth = DrawDepth::Miku;
	};

	struct Chapter2CherryRodSettings {
		String textureName = U"sprCherryAllWhite";
		ColorF color = Palette::White;
		double startX = 16.0;
		int32 columnCount = 25;
		double columnSpacing = 32.0;
		double topY = 16.0;
		double bottomY = 592.0;
		double rodLength = 152.0;
		double cherrySpacing = 16.0;
		double scale = 1.55;
		double moveDistance = 44.0;
		int32 moveTime = 40;
		int32 holdTime = 0;
		double depth = DrawDepth::Cherry + 5.0;
		bool canPlayerKill = true;
	};

	struct Chapter2CherryRodWaveSettings {
		double amplitude = 24.0;
		int32 periodStep = 80;
		double columnPhaseStep = 0.45;
		int32 columnStartIntervalStep = 3;
		int32 fadeInStep = 20;
		double topDirection = 1.0;
		double bottomDirection = -1.0;
	};

	class AvoidanceManager {
	private:
		StockNearGameObjects stockNearGameObjects;
		StockNearGameObjects stockBulletsNearGameObjects;
		GameObjects gameObjects;
		Array<std::shared_ptr<Cherry>> inactiveCherries;
		mutable Array<GameObject*> sortedDrawList;
		mutable bool drawListDirty = true;
		ColorF backgroundColor = ColorF(0.8, 1.0);

		//弾丸関連
		double bulletSpeed = 8;
		int32 bulletMaxNum = 5;

		//血しぶき数
		int32 bloodNum = 80;
		//血を生成したかどうか
		bool isGenerateBloods = false;

		int32 previousStep = -1;
		int32 step = 0;
		int32 activeChapter = 0;
		InstanceManager instances;
		Chapter5Script chapter5Script;

		// Chapter 9: Hamilton Path prototype
		Array<Vec3> chapter9Platforms;
		Array<std::pair<int32, int32>> chapter9Edges;
		Array<bool> chapter9VisitedNodes;
		Array<int32> chapter9PlatformStates;
		Vec3 chapter9PlayerPos{ 0, 0, 0 };
		Vec3 chapter9PlayerVelocity{ 0, 0, 0 };
		int32 chapter9CurrentNode = 0;
		int32 chapter9GroundedPlatform = -1;
		bool chapter9CanDoubleJump = true;
		Global::Direction chapter9PlayerDirection = Global::Direction::RIGHT;
		bool chapter9Completed = false;

		// スクリーンシェイク関連
		bool screenShakeActive = false;
		Stopwatch screenShakeStopwatch;
		double screenShakeAmplitude = 0.0;
		int32 screenShakeDurationStep = 1;
		double screenShakeFrequency = 1.0;

		// チャプター遷移フェード関連
		struct ScreenLayer {
			ColorF color{ 0.0, 0.0 };
			int32 start = 0;
			int32 duration = 0;
			bool reveal = false;
		};
		ScreenLayer screenFade;
		ScreenLayer screenFlash;
		void drawScreenEffects() const;
		void resetScreenEffects();

		bool chapterTransitionFadeActive = false;
		Stopwatch chapterTransitionFadeStopwatch;
		int32 chapterTransitionFadeDurationStep = 40;
		ColorF chapterTransitionFadeColor = ColorF{ 0.0, 0.0, 0.0, 1.0 };

		int32 getChapterFromStep(int32 targetStep) const;
		ChapterSettings createChapterSettings(int32 chapter) const;
		void applyChapterSettings(const ChapterSettings& settings);
		void addPeripheryBlockSettings(Array<BlockPlacement>& blocks) const;
		void addFloorBlockSettings(Array<BlockPlacement>& blocks, Vec2 basePos) const;
		std::shared_ptr<Cherry> acquireCherry(const Vec2& pos, const Cherry::Settings& settings);
		void recycleCherry(const std::shared_ptr<Cherry>& cherry, bool notifyDestroy = true);
		void recycleAllCherries();
		void markDrawListDirty();
		void rebuildDrawListIfNeeded() const;
		void createChapter2MeasureGuide(int32 index);
		void createChapter2MeasureFill(int32 index);
		void updateChapter2Measurements(int32 localStep);
		void createChapter2SatBarrage();
		void createChapter2SatResultBarrage();
		void createChapter2MikuHandBarrage();
		double getScreenShakeOffset() const;
		double getChapterTransitionFadeAlpha() const;
		double getChapter4CameraScale() const;
		Vec2 getChapter4CameraCenter() const;
		void requestChapterTransitionFade(int32 durationStep = 40);
		void drawChapter1OpeningFade() const;
		void drawChapter1EndingFade() const;
		void drawChapter1SniperSights() const;
		void drawChapter2SatBarrageMasks() const;
		void drawChapter2SniperSight() const;
		void drawChapter4OpeningBlackout() const;
		void drawChapter4SightOuterMask() const;
		void drawChapter4SightForeground() const;
		void drawChapter4SightInnerMask() const;
		void drawChapter4OpeningFlash() const;
		void resetChapter9HamiltonPath(bool regenerateLayout = false);
		void drawChapter9HamiltonPath() const;
	public:
		AvoidanceManager();

		void setUpObjects(int32 chapter);
		void setUpTutorialObjects();
		void update();
		void update(const ReplayInputFrame& input);
		void updateTutorial();
		void updateTutorial(const ReplayInputFrame& input);
		void debug();
		void draw() const;
		void setStep(int32 newStep);
		int32 getActiveChapter() const;
		// Music steps. Fade and flash are independent; flash is drawn on top.
		void blackout();
		void clearBlackout();
		void setScreenColor(ColorF color);
		void fadeIn(int32 durationStep, ColorF color = Palette::Black);
		void fadeOut(int32 durationStep, ColorF color = Palette::Black);
		void flash(int32 durationStep, ColorF color = Palette::White);

		void requestScreenShake(
			double amplitude = 6.0,
			int32 durationStep = 18,
			double frequency = 0.85);

		void setPlayerFrozen(bool value, PlayerFreezeLevel level = PlayerFreezeLevel::InputOnly) {
			if (auto player = getPlayer()) player->setFrozen(value, level);
		}
		std::shared_ptr<Player> getPlayer();
		Array<std::shared_ptr<Cherry>> getCherries();
		Array<std::shared_ptr<Block>> getBlocks();
		std::shared_ptr<Miku> getMiku();

		template<class T>
		void createCherry(double x, double y) {
			createCherry(Vec2{ x, y }, Cherry::Settings{ .scriptFactory = &makeCherryScript<T> });
		}
		void createCherry(std::shared_ptr<Cherry> cherry);
		void createCherry(const Vec2& pos, const Cherry::Settings& settings);
		std::function<std::shared_ptr<Cherry>()> makeCherryFactory(const Cherry::Settings& settings);
		std::function<std::shared_ptr<Cherry>()> makeCherryFactory(
			const String& textureName,
			const ColorF& color,
			Cherry::Behavior behavior = nullptr);

		void createPeripheryBlocks();
		void createFloorBlocks(Vec2 basePos);

		void chapter1();
		void chapter2();
		void chapter3();
		void chapter4();
		void chapter5();
		void chapter6();
		void chapter9(const ReplayInputFrame& input);

		//cherry生成パターン
		void createChapter2CherryRods(const Chapter2CherryRodSettings& settings = Chapter2CherryRodSettings{});
		void requestChapter2CherryRodMove(int32 staggerColumnCount, int32 intervalStep);
		void startChapter2CherryRodWave(const Chapter2CherryRodWaveSettings& settings = Chapter2CherryRodWaveSettings{});
		void requestChapter1RedSightRadialBarrageState(bool isAttackState);
		void requestChapter1BlueSightRadialBarrageState(bool isAttackState);
		void requestChapter1GreenSightRadialBarrageState(bool isAttackState);
		void requestChapter2MikuHandBarrageState(bool isAttackState);
		void createChapter4OpeningAppleFlow(bool isSecondFlow = false);
		void createCherrySpread(Vec2 pos, int32 num, double spd, const std::function<std::shared_ptr<Cherry>()>& factory);
	};
}
