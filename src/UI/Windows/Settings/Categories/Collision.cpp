#include "UI/Windows/Settings/Categories/Collision.hpp"

#include "UI/Controls/Slider.hpp"
#include "UI/Core/ImUtil.hpp"
#include "Config/Config.hpp"
#include "UI/Controls/CheckBox.hpp"
#include "UI/Controls/Text.hpp"

namespace GTS {


	CategoryCollision::CategoryCollision() {
		m_name = "Collision";
	}

	void CategoryCollision::DrawLeft() {

		ImUtil_Unique
		{

			PSString T0 = "Visualize collision shapes for debugging purposes.\n"
						  "- Yellow: Capsule colliders\n"
						  "- Magenta: Simple convex vertices colliders.\n"
						  "- 青色：由骨骼驱动的凸顶点碰撞体。";

			PSString T1 = "Show bumper collision shapes.\n"
				          "这些纯粹是视觉效果。角色缓冲碰撞已禁用。";

			if (ImGui::CollapsingHeader("碰撞体调试", ImUtil::HeaderFlagsDefaultOpen)) {

				ImGuiEx::CheckBox("绘制调试形状", &Config::Collision.bDrawDebugShapes, T0);
				ImGuiEx::CheckBox("绘制缓冲碰撞体形状", &Config::Collision.bDrawBumpers, T1);
				ImGui::Spacing();
			}

		}

		ImUtil_Unique
		{

			PSString T0 = "Enable bone-driven collision updates for followers.\n"
						  "注意：不建议启用此项。（原因请参阅帮助提示。）";

		    PSString THelp = "Bone-driven collision dynamically adjusts the collision shape by tracking specific bones (such as the head, arms, and legs).\n"
						     "This results in more accurate collision but comes at a higher performance cost, so it is only enabled for the player by default.\n\n"
						     "The simple collider uses uniform scaling: the original collision shape from the base game is scaled up or down as a whole.\n"
						     "It does not change shape or follow individual bones, and only updates when the character's scale or state changes\n"
						     "（例如在行走、潜行或游泳之间切换时）。";

			PSString TDMax = "Maximum scale allowed for bone driven collision shape.\n\n"
							 "Note: A cap for this exists for performance reasons.\n"
							 "建议将其保持在 50.0x。";

			PSString TWidth = "调整碰撞形状相对基础大小的水平宽度。";

			if (ImGui::CollapsingHeader("骨骼驱动碰撞体", ImUtil::HeaderFlagsDefaultOpen)) {

				ImGuiEx::HelpText("What it this", THelp);

				ImGuiEx::CheckBox("为随从启用骨骼驱动的碰撞更新", &Config::Collision.bEnableBoneDrivenCollisionUpdatesFollowers, T0);
				ImGuiEx::SliderF("最大体型比例", &Config::Collision.fDynamicColliderMaxUpdateScale, 10.0f, 250.0f, TDMax, "%.2fx");
				ImGuiEx::SliderF("基础宽度", &Config::Collision.fBoneDrivenWidthMultBase, 0.5f, 3.0f, TWidth, "%.2fx");
				ImGuiEx::SliderF("潜行宽度", &Config::Collision.fBoneDrivenWidthMultSneaking, 0.5f, 3.0f, TWidth, "%.2fx");
				ImGuiEx::SliderF("爬行宽度", &Config::Collision.fBoneDrivenWidthMultCrawling, 0.5f, 3.0f, TWidth, "%.2fx");
				ImGuiEx::SliderF("俯卧宽度", &Config::Collision.fBoneDrivenWidthMultProning, 0.5f, 3.0f, TWidth, "%.2fx");
				ImGuiEx::SliderF("游泳宽度", &Config::Collision.fBoneDrivenWidthMultSwimming, 0.5f, 3.0f, TWidth, "%.2fx");

				ImGui::Spacing();
			}
		}
	}

	void CategoryCollision::DrawRight() {

		ImUtil_Unique
		{

			PSString TWidth = "Adjusts the character's collision width (left/right) relative to the base size.\n"
							  "1.00x = 默认宽度。数值越高，碰撞体越宽；数值越低，碰撞体越窄。";

			PSString THeight = "Adjusts the character's collision height multiplier (up/down) relative to the base size.\n"
				               "1.00x = 站立高度。";

			PSString TMax = "Maximum scale allowed for the simple (non bone driven) collision shape.\n\n"
							"Note: NPC movement is navmesh-based, not true physics navigation. Very large colliders can increase the chance of getting stuck,\n"
							"or trigger physics instability (which can lead to lag).\n\n"
							"Note 2: This shape also affects projectile collision (ie. arrows and fireballs for example) and melee collision (if precision is not installed).\n"
						    "若不打算使用 GTS NPC，最好保持 1.0；否则建议最大体型约为 50x。";

			PSString TMin = "Minimum scale allowed for the simple collision shape.\n"
				            "作为安全下限，防止碰撞体过小导致穿模或行为不稳定。";

			if (ImGui::CollapsingHeader("简单碰撞体", ImUtil::HeaderFlagsDefaultOpen)) {

				ImGuiEx::SliderF("基础宽度", &Config::Collision.fSimpleDrivenWidthMultBase, 0.5f, 3.0f, TWidth, "%.2fx");
				ImGuiEx::SliderF("潜行宽度", &Config::Collision.fSimpleDrivenWidthMultSneaking, 0.5f, 3.0f, TWidth, "%.2fx");
				ImGuiEx::SliderF("爬行宽度", &Config::Collision.fSimpleDrivenWidthMultCrawling, 0.5f, 3.0f, TWidth, "%.2fx");
				ImGuiEx::SliderF("俯卧宽度", &Config::Collision.fBoneDrivenWidthMultCrawling, 0.5f, 3.0f, TWidth, "%.2fx");
				ImGuiEx::SliderF("游泳宽度", &Config::Collision.fBoneDrivenWidthMultSwimming, 0.5f, 3.0f, TWidth, "%.2fx");

				ImGuiEx::SliderF("最大体型比例", &Config::Collision.fMSimpleDrivenColliderMaxScale, Config::Collision.fMSimpleDrivenColliderMinScale, 250.0f, TMax, "%.2fx");
				ImGuiEx::SliderF("最小体型比例", &Config::Collision.fMSimpleDrivenColliderMinScale, 0.05f, Config::Collision.fMSimpleDrivenColliderMaxScale, TMin, "%.2fx");

				ImGuiEx::SliderF("游泳高度", &Config::Collision.fSimpleDrivenHeightMultSwimming, 0.1f, 1.0f, THeight, "%.2fx");
				ImGuiEx::SliderF("潜行高度", &Config::Collision.fSimpleDrivenHeightMultSneaking, 0.1f, 1.0f, THeight, "%.2fx");
				ImGuiEx::SliderF("爬行高度", &Config::Collision.fSimpleDrivenHeightMultCrawling, 0.1f, 1.0f, THeight, "%.2fx");

				ImGui::Spacing();
			}

		}

		ImUtil_Unique
		{

			PSString THelp = "The game gives every actor the same step height and the same maximum walkable slope regardless of size.\n"
							 "A large character is therefore stopped by the same 31 unit rock that stops a normal one, which is what makes\n"
							 "巨人会被小地形卡住。这些设置都会随角色体型缩放。";

			PSString T0 = "根据角色体型缩放台阶高度和可通行坡度。适用于玩家和 NPC。";

			PSString TStep = "How much step height follows the character's scale.\n"
							 "0.00x 保持原版的台阶高度，1.00x 则完全按体型成比例（10 倍体型的角色能跨过 310 单位，而不是 31 单位）。";

			PSString TSlope = "Steepest surface a fully scaled character will treat as walkable.\n\n"
							  "Note: Values near 90 degrees stop the game from blocking near vertical surfaces at all, which lets the\n"
							  "物理求解器会将角色甩飞。70 左右通常是最高安全值。";

			PSString TRamp = "达到最大坡度时的体型比例。低于此比例时，角度将从原版数值插值计算。";

			PSString TMax = "台阶高度和坡度停止增加的体型。";

			PSString TRadius = "How much the collision shape's edge rounding follows the character's scale.\n\n"
							   "The game rounds every character's collider by a fixed amount regardless of size, so a large character\n"
							   "ends up with a proportionally sharp bottom rim that snags on terrain a small one rides over.\n"
							   "0.00x is the vanilla fixed rounding, 1.00x keeps it proportional. The shape is shrunk to compensate,\n"
							   "因此提高此项不会使碰撞体变宽。";

			if (ImGui::CollapsingHeader("地形通行", ImUtil::HeaderFlagsDefaultOpen)) {

				ImGuiEx::HelpText("What is this", THelp);

				ImGuiEx::CheckBox("缩放地形穿越", &Config::Collision.bScaleTraversal, T0);
				ImGuiEx::SliderF("台阶高度缩放", &Config::Collision.fTraversalStepScaling, 0.0f, 1.0f, TStep, "%.2fx");
				ImGuiEx::SliderF("最大坡度", &Config::Collision.fTraversalMaxSlopeDegrees, 45.0f, 85.0f, TSlope, "%.0f°");
				ImGuiEx::SliderF("坡道爬升比例", &Config::Collision.fTraversalSlopeRampScale, 1.0f, 20.0f, TRamp, "%.2fx");
				ImGuiEx::SliderF("最大体型比例", &Config::Collision.fTraversalMaxScale, 1.0f, 100.0f, TMax, "%.2fx");
				ImGuiEx::SliderF("碰撞体边缘圆角", &Config::Collision.fConvexRadiusScaling, 0.0f, 1.0f, TRadius, "%.2fx");

				ImGui::Spacing();
			}
		}
	}
}
