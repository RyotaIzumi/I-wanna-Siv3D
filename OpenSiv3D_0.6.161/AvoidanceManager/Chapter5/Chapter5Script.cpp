#include "Chapter5Script.h"
#include "Chapter5Objects.generated.h"
#include "Chapter5Patterns.h"
#include "../AvoidanceManager.h"

namespace Iwanna {
	void Chapter5Script::reset() {
		spiralID = {};
		const Vec2 center{ Global::windowWidth * 0.5, Global::windowHeight * 0.5 };
		constexpr int32 initialMoveSteps = 10;
		openingSights = Chapter5Patterns::makeSightRing(center, 160.0, 0, 10, initialMoveSteps,
			{ Palette::Red, Palette::Red,Palette::Red });
	}

	void Chapter5Script::update(AvoidanceManager& manager, const Timeline& timeline, InstanceManager& instances) {
		for (const auto& sight : openingSights) {
			timeline.at(sight.startStep, [&]() {
				instances.instanceCreate<ObjOpeningSight>(sight.from.x, sight.from.y, sight, firstCrossBarrageStep, manager.getPlayer());
			});
		}

		timeline.at(0, [&]() {
			manager.fadeOut(0);
			manager.setPlayerFrozen(true, PlayerFreezeLevel::Full);
		});

		// step 30
		timeline.at(revealStep, [&]() {
			manager.fadeIn(fadeSteps);
			manager.flash(fadeSteps, ColorF{ 1, 1, 1,0.6 });
		});

		// 十字段1,
		timeline.at(firstCrossBarrageStep, [&]() {
			for(int i = 0; i < 5; i++) {
				manager.createCherry<ShootUpFiveCherryCh5>(64 + i * 112, 650);
			}

			const auto player = manager.getPlayer();
			if (player) instances.instanceCreate<ObjCrossManager>(player->pos.x, player->pos.y, instances, CrossAim::AtPlayer);

			manager.setPlayerFrozen(false);
		});

		timeline.at(firstCrossBarrageStep + 12, [&]() {

			const auto player = manager.getPlayer();
			if (player) instances.instanceCreate<ObjCrossManager>(player->pos.x, player->pos.y, instances, CrossAim::Offset45);
		});

		timeline.at(firstCrossBarrageStep + 24, [&]() {

			const auto player = manager.getPlayer();
			if (player) instances.instanceCreate<ObjCrossManager>(player->pos.x, player->pos.y, instances, CrossAim::AtPlayer);
			instances.forEachActive<ObjOpeningSight>([](const ObjOpeningSight& sight) {
				sight.fadeOutPlayerLine(20);
			});
		});
	}
}
