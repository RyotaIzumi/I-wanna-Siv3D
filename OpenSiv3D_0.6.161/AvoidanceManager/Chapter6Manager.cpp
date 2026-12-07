#include "AvoidanceManager.h"

namespace Iwanna {
	namespace {
		constexpr int32 TargetSum = 27;
		constexpr size_t GroupSize = 3;
		constexpr double WallSpeed = 14.0;
		constexpr double WallX = 784.0;
		constexpr double WallTopY = 22.0;
		// The grounded player's hitbox starts at Y=529.5. Wall cherries have radius 10.
		constexpr double WallLastSafeY = 544;
		constexpr double WallSpacing = (WallLastSafeY - WallTopY) / (TargetSum - 1);
		const ColorF WallColor{ 0.93, 0.36, 0.78 };

		Vec2 wallStockPosition(int32 index) {
			return Vec2{ WallX, WallTopY + index * WallSpacing };
		}
		constexpr int32 WallDuration = 60;

		RectF launcherBounds(const Vec2& center) {
			return RectF{ center.x - 22.0, center.y - 17.0, 44.0, 34.0 };
		}
	}

	void AvoidanceManager::resetChapter6Partition() {
		partitionLaunchers = {
			{ 7, { 110, 550 } }, { 9, { 182, 550 } }, { 8, { 254, 550 } },
			{ 13, { 326, 550 } }, { 7, { 398, 550 } }, { 11, { 470, 550 } },
			{ 9, { 542, 550 } }, { 8, { 614, 550 } }, { 9, { 686, 550 } },
		};
		partitionSelection.clear();
		partitionCommitted.clear();
		partitionWallTimer = 0;
		partitionErrorTimer = 0;
		partitionDownWasPressed = false;
		partitionCompleted = false;
		partitionTimedOut = false;
	}

	void AvoidanceManager::updateChapter6Partition(const ReplayInputFrame& input) {
		if (gameObjects.player->getIsDead() || partitionCompleted) {
			return;
		}

		const bool undo = input.downPressed && !partitionDownWasPressed;
		partitionDownWasPressed = input.downPressed;
		if (partitionErrorTimer > 0) {
			--partitionErrorTimer;
		}

		if (partitionWallTimer > 0) {
			--partitionWallTimer;
			if (partitionWallTimer == 0) {
				partitionCompleted = partitionCommitted.size() == partitionLaunchers.size();
			}
			return;
		}

		if (undo) {
			if (!partitionSelection.isEmpty()) {
				partitionSelection.pop_back();
			}
			else if (!partitionCommitted.isEmpty()) {
				for (size_t count = 0; count < GroupSize; ++count) {
					partitionLaunchers[partitionCommitted.back()].committed = false;
					partitionCommitted.pop_back();
				}
			}
			partitionErrorTimer = 0;
		}

		Cherry::Settings shot;
		shot.textureName = U"sprCherryAllWhite";
		shot.scale = 0.8;

		int32 sum = 0;
		for (const size_t index : partitionSelection) {
			sum += partitionLaunchers[index].value;
		}

		for (const auto& bullet : gameObjects.bullets) {
			if (bullet->isDelete || bullet->isOutOfScreen) {
				continue;
			}
			for (size_t index = 0; index < partitionLaunchers.size(); ++index) {
				const auto& launcher = partitionLaunchers[index];
				if (launcher.committed || partitionSelection.includes(index)
					|| !launcherBounds(launcher.center).intersects(bullet->getBroadRect())) {
					continue;
				}
				partitionSelection << index;
				sum += launcher.value;
				bullet->isDelete = true;

				shot.color = ColorF{ 1.0, 0.72, 0.32, 0.5 };
				constexpr double launchSpeed = 8.0;
				constexpr double gravity = 0.3;
				constexpr double firstAngle = 33.0;
				constexpr double spreadAngle = 114.0;
				const Vec2 spawnPos = launcher.center + Vec2{ 0.0, -24.0 };
				for (int32 shotIndex = 0; shotIndex < launcher.value; ++shotIndex) {
					const double angle = firstAngle + spreadAngle * shotIndex / (launcher.value - 1);
					const double radians = Math::ToRadians(angle);
					const Vec2 launchVelocity{
						launchSpeed * Math::Cos(radians), -launchSpeed * Math::Sin(radians)
					};
					shot.behavior = [launchVelocity](Cherry& cherry, int32 age) {
						cherry.pos += launchVelocity + Vec2{ 0.0, gravity * age };
					};
					createCherry(spawnPos, shot);
				}
				break;
			}
			if (sum >= TargetSum) {
				break;
			}
		}

		const bool validGroup = sum == TargetSum && partitionSelection.size() == GroupSize;
		if (validGroup) {
			for (const size_t index : partitionSelection) {
				partitionLaunchers[index].committed = true;
				partitionCommitted << index;
			}
		}

		if (sum >= TargetSum) {
			for (const auto& bullet : gameObjects.bullets) {
				bullet->isDelete = true;
			}

			partitionWallTimer = WallDuration;
			partitionErrorTimer = validGroup ? 0 : WallDuration + 45;
			shot.color = WallColor;
			shot.scale = 1.0;
			shot.behavior = [](Cherry& cherry, int32) {
				cherry.speed = WallSpeed;
				cherry.dir = 180.0;
			};
			for (int32 index = 0; index < sum; ++index) {
				createCherry(wallStockPosition(index), shot);
			}
			partitionSelection.clear();
			return;
		}
	}

	void AvoidanceManager::drawChapter6Partition() const {
		const ColorF textColor{ 0.92, 0.96, 1.0 };
		const ColorF accent{ 0.37, 0.92, 0.78 };
		const auto& font = FontAsset(U"Button");

		for (size_t index = 0; index < partitionLaunchers.size(); ++index) {
			const auto& launcher = partitionLaunchers[index];
			const RectF bounds = launcherBounds(launcher.center);
			const bool selected = partitionSelection.includes(index);
			const ColorF border = launcher.committed ? ColorF{ 0.28, 0.36, 0.46 }
				: selected ? accent : ColorF{ 0.57, 0.68, 0.90 };
			bounds.draw(selected ? ColorF{ 0.11, 0.31, 0.29 } : ColorF{ 0.10, 0.14, 0.24 });
			bounds.drawFrame(2.0, 0.0, border);
			font(Format(launcher.value)).drawAt(launcher.center, launcher.committed ? border : textColor);
		}

		String numbers;
		int32 sum = 0;
		for (size_t slot = 0; slot < Max(GroupSize, partitionSelection.size()); ++slot) {
			if (slot > 0) {
				numbers += U" + ";
			}
			if (slot < partitionSelection.size()) {
				const int32 value = partitionLaunchers[partitionSelection[slot]].value;
				numbers += Format(value);
				sum += value;
			}
			else {
				numbers += U"_";
			}
		}

		Rect{ 228, 45, 344, 105 }.draw(ColorF{ 0.045, 0.065, 0.11 });
		font(U"3-Partition Attack").drawAt(Vec2{ 400, 63 }, accent);
		font(U"Target ", TargetSum, U"   |   Groups ", partitionCommitted.size() / GroupSize,
			U" / ", partitionLaunchers.size() / GroupSize).drawAt(Vec2{ 400, 88 }, textColor);
		font(numbers, U" = ", sum).drawAt(Vec2{ 400, 114 }, textColor);
		font(U"[Z] Select   [Down] Undo").drawAt(Vec2{ 400, 137 }, textColor);

		const auto& wallTexture = TextureAsset(U"sprCherryAllWhite");
		const Vec2 targetPos = wallStockPosition(TargetSum - 1);
		wallTexture.drawAt(targetPos.x, targetPos.y - 1.0, ColorF{ 1.0, 0.83, 0.29, 0.55 });
		Circle{ targetPos, 10.0 }.drawFrame(1.5, 0.0, ColorF{ 1.0, 0.83, 0.29 });
		for (int32 index = 0; index < sum; ++index) {
			const Vec2 pos = wallStockPosition(index);
			wallTexture.drawAt(pos.x, pos.y - 1.0, WallColor);
		}
		if (partitionTimedOut) {
			font(U"Time up").drawAt(Vec2{ 400, 185 }, ColorF{ 1.0, 0.54, 0.56 });
		}
		else if (partitionCompleted) {
			font(U"Partition complete!").drawAt(Vec2{ 400, 185 }, accent);
		}
		else if (partitionErrorTimer > 0) {
			font(U"Choose three numbers that sum to ", TargetSum, U".").drawAt(Vec2{ 400, 185 }, ColorF{ 1.0, 0.54, 0.56 });
		}
	}
}
