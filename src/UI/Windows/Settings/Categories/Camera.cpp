#include "UI/Windows/Settings/Categories/Camera.hpp"
#include "UI/Controls/CollapsingTabHeader.hpp"

#include "UI/Controls/Slider.hpp"
#include "UI/Core/ImUtil.hpp"

#include "Config/Config.hpp"

#include "UI/Controls/CheckBox.hpp"
#include "UI/Controls/ComboBox.hpp"
#include "UI/Controls/Text.hpp"

namespace GTS {

	static void DrawCameraOffsets(const char* a_title, const char* a_toolip, std::array<float, 3>* a_offsets) {

	    ImGui::BeginGroup();

		ImGuiEx::SliderF3(a_title, &a_offsets->at(0), -175.f, 175.f, nullptr, "%.1f");

	    ImGui::EndGroup();

	    // Applies to the whole group
	    if (ImGui::IsItemHovered()) {
	        ImGui::SetTooltip(a_toolip);
	    }
	}

	static void DrawCameraSettings(CameraOffsets_t* a_set, const char* a_title) {

	    PSString T0 = "选择镜头应追踪的双足骨架骨骼。";

		ImGuiEx::ComboEx<LCameraTrackBone_t>("以骨骼为中心", a_set->sCenterOnBone, T0);

		ImUtil_Unique 
		{
			DrawCameraOffsets(
				"偏移 | 站立",
				"Adjust camera offsets when standing.\n"
				"左/右 | 前/后 | 上/下",
				&a_set->f3NormalStand
			);
		}

		ImUtil_Unique 
		{
			DrawCameraOffsets(
				"偏移量 | 站立战斗",
				"Adjust camera offsets when standing and in combat.\n"
				"左/右 | 前/后 | 上/下",
				&a_set->f3CombatStand
			);
		}

		ImUtil_Unique 
		{
			DrawCameraOffsets(
				"偏移 | 爬行",
				"Adjust camera offsets while sneaking, crawling, or prone.\n"
				"左/右 | 前/后 | 上/下",
				&a_set->f3NormalCrawl
			);
		}

		ImUtil_Unique 
		{
			DrawCameraOffsets(
				"偏移 | 爬行战斗",
				"Adjust camera offsets while sneaking, crawling, or prone and in combat.\n"
				"左/右 | 前/后 | 上/下",
				&a_set->f3CombatCrawl
			);
		}

		ImGui::Spacing();
	}

	void DrawPlayerShake() {
		PSString T0 = "调整玩家执行动作时的镜头震动强度。";
		PSString T1 = "更改自身大小或体型动作引起的第一人称镜头震动强度";
		PSString T2 = "改变玩家镜头震动计算的范围倍率。数值越大，震动能在越远的距离上发生。";
		ImGuiEx::SliderF("玩家震动强度", &Config::Camera.fCameraShakePlayer, 0.1f, 3.0f, T0, "%.2fx");
		ImGuiEx::SliderF("第一人称震动强度", &Config::Camera.fCameraShakePlayerFP, 0.0f, 1.0f, T1, "%.2fx");
		ImGuiEx::SliderF("玩家震动范围", &Config::Camera.fCameraShakeDistanceMultPlayer, 0.25f, 3.0f, T2, "%.2fx");
	}
	void DrawNPCShake() {
		PSString T0 = "调整 NPC 引起的镜头震动强度。";
		PSString T1 = "改变 NPC 镜头震动计算的范围倍率。数值越大，震动能在越远的距离触发。";
		
		ImGuiEx::SliderF("NPC 震动强度", &Config::Camera.fCameraShakeOther, 0.1f, 3.0f, T0, "%.2fx");
		ImGuiEx::SliderF("NPC震动范围", &Config::Camera.fCameraShakeDistanceMultNPC, 0.25f, 3.0f, T1, "%.2fx");
	}

	CategoryCamera::CategoryCamera() {
		m_name = "Camera";
	}

	void CategoryCamera::DrawLeft() {
		static ImGuiEx::CollapsingTabHeader ActionHeader (
            "体型震动设置",
			{
				"玩家",
				"NPC",
			}
        );

        if (ImGuiEx::BeginCollapsingTabHeader(ActionHeader)) {
            // Content based on active tab
            switch (ActionHeader.GetActiveTab()) {
                case 0: DrawPlayerShake();          	break;
                case 1: DrawNPCShake();       			break;
				default:                              	break;
            }
        }
        ImGuiEx::EndCollapsingTabHeader(ActionHeader);

	    ImUtil_Unique 
		{

	        PSString T0 = "Change the height multiplier of the camera while crawling.\n"
						  "1st Person | 3rd Person\n\n"
						  "注意：如果你正在使用 smoothcam，第三人称可能无法正常工作。";

			if (ImGui::CollapsingHeader("爬行高度", ImUtil::HeaderFlagsDefaultOpen)) {
				//Temp Store
				static constexpr std::array Temp = { &Config::Camera.fFPCrawlHeightMult,  &Config::Camera.fTPCrawlHeightMult };

				ImGuiEx::SliderF2("爬行高度倍率", Temp.at(0), 0.01f, 1.0f, T0, "%.1fx");
	            ImGui::Spacing();
	        }
	    }

	    ImUtil_Unique 
		{

	        PSString T0 = "启用镜头与角色的碰撞。";
	        PSString T1 = "启用镜头与树木的碰撞。";
	        PSString T2 = "启用镜头与碎片（带物理效果的物体）之间的碰撞。";
	        PSString T3 = "启用镜头与地形的碰撞。";
	        PSString T4 = "启用镜头与静态物体（基本上是任何固体、不可移动的物体）的碰撞。";
	        PSString T5 = "Change the scale at which the above collision settings should apply.";

	        if (ImGui::CollapsingHeader("镜头碰撞", ImUtil::HeaderFlagsDefaultOpen)) {
				ImGuiEx::CheckBox("与角色发生碰撞", &Config::Camera.bCamCollideActor, T0);
	            ImGui::SameLine();
				ImGuiEx::CheckBox("与树木碰撞", &Config::Camera.bCamCollideTree, T1);
				ImGuiEx::CheckBox("与碎片碰撞", &Config::Camera.bCamCollideDebris, T2);
	            ImGui::SameLine();
				ImGuiEx::CheckBox("与地形碰撞", &Config::Camera.bCamCollideTerrain, T3);
				ImGuiEx::CheckBox("与静态物体碰撞", &Config::Camera.bCamCollideStatics, T4);
				ImGuiEx::SliderF("应用时的体型", &Config::Camera.fModifyCamCollideAt, 0.0f, 50.0f, T5, "%.1fx");
	            ImGui::Spacing();
	        }
	    }

	    ImUtil_Unique 
		{

	        PSString T0 = "Offsets the 3rd person camera's minimum zoom distance.\n"
	    	              "Combined with the maximum distance this affects the distance from the player\n"
	    	              "镜头视角切换为第一人称的位置。";

	        PSString T1 = "Offsets the 3rd person camera's maximum zoom distance.\n"
	    	              "Higher values will zoom out the camera more.\n"
	    	              "Combined with the minimum distance this affects the distance from the player\n"
	    	              "镜头视角切换为第一人称的位置。";

			PSString T2 = "改变镜头档位之间切换的过渡速度。";

	        PSString T3 = "Changes the camera's zoom step divisor.\n"
						  "Lower values increase the ammount of zoom steps,\n"
	    				  "whilst higher values decrease them.\n";

			PSString T4 = "Toggle whether this mod should override skyrim's camera settings.\n"
						  "Note: Requires a game restart after disabling for the original values to be reapplied.\n\n"
						  "建议保持启用此项。";

	        PSString THelp = "These are the same settings as can be found in skyrim.ini.\n"
				             "They're added here for convenience.\n\n"
				             "Note 1: The settings here will continiously override the game's settings,\n"
				             "so no matter what values you set in any ini file or if another mod changes them, they will be overridden by the values set here.\n\n"
							 "Note 2: Its heavily recommended that you do not change the distance settings. This mod's camera system works best if these are left at their default values.\n\n"
	    					 "Defaults:\n"
	    					 " - Min: 150.0\n"
							 " - Max: 600.0\n"
							 " - Zoom: 0.8\n"
							 " - Step: 0.075\n";

	        if (ImGui::CollapsingHeader("天际镜头设置", ImUtil::HeaderFlagsDefaultOpen)) {

				ImGuiEx::HelpText("What is this", THelp);

				ImGuiEx::CheckBox("启用调整", &Config::Camera.bEnableSkyrimCameraAdjustments, T4);

				ImGui::BeginDisabled(!Config::Camera.bEnableSkyrimCameraAdjustments);

				ImGuiEx::SliderF("最小距离", &Config::Camera.fCameraDistMin, -100.0f, 300.0f, T0, "%.1f");
				ImGuiEx::SliderF("最大距离", &Config::Camera.fCameraDistMax, 50.0f, 1200.0f, T1, "%.1f");
				ImGuiEx::SliderF("缩放速度", &Config::Camera.fCameraZoomSpeed, 0.1f, 10.0f, T2, "%.1f");
				ImGuiEx::SliderF("缩放步长", &Config::Camera.fCameraIncrement, 0.01f, 0.25f, T3, "%.3f");

				ImGui::EndDisabled();


	            ImGui::Spacing();
	        }
	    }

	}

	void CategoryCamera::DrawRight() {

	    ImUtil_Unique 
		{

	        PSString T0 = "启用自动镜头。";
			PSString T1 = "切换第三人称镜头模式。";
			PSString T2 = "Disables bone based tracking (Same as selecting \"None\" at the \"Center On Bone\" Option) when a game menu is open.\n"
			              "这会启用与“Show Player In Inventory”等 mod 的兼容。";

			//Hack
            auto CamState = std::bit_cast<int*>(&Persistent::TrackedCameraState.value);

	        if (ImGui::CollapsingHeader("自动镜头", ImUtil::HeaderFlagsDefaultOpen)) {
				ImGuiEx::CheckBox("启用自动镜头", &Config::Camera.bAutomaticCamera, T0);
				ImGuiEx::CheckBox("在菜单中禁用骨骼追踪", &Config::Camera.bDisableBoneTrackingInMenus, T2);
				ImGuiEx::IComboEx<LCameraMode_t>("镜头模式", CamState, T1, !Config::Camera.bAutomaticCamera);
	        	ImGui::Spacing();
	        }
	    }

	    ImGui::BeginDisabled(!Config::Camera.bAutomaticCamera);


		static ImGuiEx::CollapsingTabHeader ActionHeader (
            "镜头模式设置",
			{
				"普通镜头",
				"替代镜头",
			}
        );

        if (ImGuiEx::BeginCollapsingTabHeader(ActionHeader)) {
            // Content based on active tab
            switch (ActionHeader.GetActiveTab()) {
                case 0: DrawCameraSettings(&Config::Camera.OffsetsNormal, "普通镜头");          break;
                case 1: DrawCameraSettings(&Config::Camera.OffsetsAlt, "替代镜头");        break;
				default:                              	break;
            }
        }
        ImGuiEx::EndCollapsingTabHeader(ActionHeader);

		ImGui::EndDisabled();

		ImUtil_Unique
		{
			if (ImGui::CollapsingHeader("镜头视锥体", ImUtil::HeaderFlagsDefaultOpen)) {

				PSString T1 = "Dynamically change the camera's near distance frustrum value to fix clipping issues when small.\n"
					          "May introduce visual issues such as moving/disappearing shadows.\n\n"
					          "Starts applyng when smaller than 1.0x scale.\n"
					          "Disables itself when past 1.0x scale\n\n"
					          "Note: Can conflict with other mods that also change this value";

				PSString T2 = "Dynamically change the camera's far distance frustrum value to fix actors/terrain/lod disapearing issues when extremely large.\n"
					          "Note: Can conflict with other mods that also change this value";

				ImGuiEx::CheckBox("动态视锥 - 近平面", &Config::Camera.bEnableAutoFNearDist, T1);
				ImGuiEx::CheckBox("动态视锥 - 远", &Config::Camera.bEnableAutoFFarDist, T2);
			}
		}
	}
}
