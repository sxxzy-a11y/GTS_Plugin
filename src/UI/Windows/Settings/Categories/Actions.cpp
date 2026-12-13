#include "UI/Windows/Settings/Categories/Actions.hpp"

#include "Config/Config.hpp"
#include "Config/ConfigModHandler.hpp"
#include "UI/Controls/CheckBox.hpp"
#include "UI/Controls/Slider.hpp"
#include "UI/Core/ImUtil.hpp"

namespace GTS {

	CategoryActions::CategoryActions() {
		m_name = "动作";
	}

	void CategoryActions::DrawLeft() {

        // ------- Misc Settings
        
		ImUtil_Unique
		{

			PSString T0 = "允许在某些动作期间调整视野（例如第二春）。";
			PSString T1 = "在某些动画动作中追踪双足骨架的骨骼位置。";

			if (ImGui::CollapsingHeader("Misc", ImUtil::HeaderFlagsDefaultOpen)) {

				ImGuiEx::CheckBox("启用视野（FOV）修改", &Config::General.bEnableFOVEdits, T0);
				if (ImGuiEx::CheckBox("在动作期间追踪骨骼", &Config::General.bTrackBonesDuringAnim, T1)) {
                    ConfigModHandler::DoCameraStateReset();
				}

                ImGui::Spacing();
			}
		}
		//------ Visuals

        ImUtil_Unique
		{

            PSString T0 = "在某些动作期间显示爱心粒子效果。";
            PSString T1 = "显示或隐藏 NPC 头顶的图标，该图标指示可对其执行的 GTS 动作。";

            if (ImGui::CollapsingHeader("视觉效果", ImUtil::HeaderFlagsDefaultOpen)) {
                ImGuiEx::CheckBox("爱心效果",&Config::General.bShowHearts, T0);
                ImGui::SameLine();
                ImGuiEx::CheckBox("显示动作图标",&Config::General.bShowIcons, T1);
                ImGui::Spacing();
            }
        }

		//----- Sneak Animations

        ImUtil_Unique
		{

            PSString T1 = "Replace sneaking with crawling for the player only.\n(Save specific setting)\n"
						  "注意：如果关闭潜行/爬行转换，你将不会自动在爬行/潜行状态间切换。";

        	PSString T2 = "Replace sneaking with crawling for followers.\n(Save specific setting)\n"
						  "注：关闭潜行/爬行过渡后，不会自动在爬行/潜行状态之间切换。";

            PSString T3 = "This mod introduces new subtle transition animations when entering/exiting sneak or crawl states.\n"
						  "This toggle disables/enables them.\n";


            if (ImGui::CollapsingHeader("Sneaking/Crawling", ImUtil::HeaderFlagsDefaultOpen)) {

                bool PlayerBusy = AnimationVars::General::IsTransitioning(PlayerCharacter::GetSingleton());
                bool FollowersBusy = false;

                for (const auto& Fol : FindTeammates()) {
                    if (Fol) {
                        if (AnimationVars::General::IsTransitioning(Fol)) {
                            FollowersBusy = true;
                            break;
                        }
                    }
                }

                ImGui::Text("以爬行替代潜行");
                ImGuiEx::CheckBox("Player##CrawlToggle", &Persistent::EnableCrawlPlayer.value, T1, PlayerBusy);
                ImGui::SameLine();
                ImGuiEx::CheckBox("Follower##CrawlToggle", &Persistent::EnableCrawlFollower.value, T2, FollowersBusy);

                ImGui::Spacing();

                ImGui::Text("潜行过渡动画");
                ImGuiEx::CheckBox("Player##STransToggle", &Config::Gameplay.ActionSettings.bSneakTransitions, T3);
                ImGui::SameLine();
                ImGuiEx::CheckBox("Follower##STransToggle", &Config::Gameplay.ActionSettings.bSneakTransitionsOther, T3);

                ImGui::Spacing();
            }
        }

        //----- Stomps/Kicks

        ImUtil_Unique
		{

        	PSString T0 = "提高/降低脚底践踏时开始足部研磨动画的几率。";
            PSString T01 = "提高/降低普通践踏时开始足部研磨动画的概率。";

        	PSString T1 = "When enabled:\n"
        				  "Replaces the light, non understomp stomp animations made by SonderBain with different\n"
        				  "由 NickNack 制作的版本。";

            PSString T3 = "切换随从的踢击等动作是否会使玩家布娃娃化";
           

			if (ImGui::CollapsingHeader("Stomps/Kicks", ImUtil::HeaderFlagsDefaultOpen)) {

				ImGuiEx::SliderF("脚底践踏研磨概率", &Config::Gameplay.ActionSettings.fPlayerUnderstompGrindChance, 0.0f, 100.0f, T0, "%.0f%%");
                ImGuiEx::SliderF("普通践踏脚部研磨概率", &Config::Gameplay.ActionSettings.fPlayerStompGrindChance, 0.0f, 100.0f, T01, "%.0f%%");
                ImGuiEx::CheckBox("备选践踏玩家", &Config::Gameplay.ActionSettings.bStompAlternative, T1);
			    ImGui::SameLine();
                ImGuiEx::CheckBox("对 NPC 使用替代践踏", &Config::Gameplay.ActionSettings.bStomAlternativeOther, T1);
                ImGuiEx::CheckBox("随从踢击影响玩家", &Config::Gameplay.ActionSettings.bEnablePlayerPushBack, T3);
			    ImGui::Spacing();
			}
        }
	}

	void CategoryActions::DrawRight() {

        //----- Vore Settings

        ImUtil_Unique
		{

			PSString T1 = "调整丸吞后获得的成长量。";
            PSString T2 = "执行任何丸吞动作时，启用《上古卷轴 V：天际》的自由镜头。";
            PSString T3 = "丸吞后增加原版角色体重。";
            PSString T4 = "允许丸吞昆虫。";
            PSString T5 = "允许丸吞亡灵角色（例如尸鬼）。";

            PSString T6 = "Toggle whether the GTS should do DV's Endo on the player and teammates instead of doing lethal vore\n"
			              "如果启用了吞噬（Devourment）兼容。";


            PSString T7 = "设置丸吞吸收的基础持续时间。实际消化时间可能因技能而更短。";
						  

            if (ImGui::CollapsingHeader("丸吞设置", ImUtil::HeaderFlagsDefaultOpen)) {

                ImGuiEx::SliderF("丸吞增益倍率", &Config::Gameplay.ActionSettings.fVoreGainMult, 0.1f, 3.0f, T1, "%.1fx");
                ImGuiEx::SliderU16("基础消化时间", &Config::Gameplay.ActionSettings.iVoreDigestSpeedTime, 40, 360, T7, "%d Seconds");
                ImGuiEx::CheckBox("允许昆虫", &Config::Gameplay.ActionSettings.bAllowInsects, T4);
                ImGui::SameLine();
                ImGuiEx::CheckBox("允许亡灵", &Config::Gameplay.ActionSettings.bAllowUndead, T5);
                ImGuiEx::CheckBox("丸吞时启用自由镜头", &Config::Gameplay.ActionSettings.bVoreFreecam, T2);
                ImGuiEx::CheckBox("丸吞后增加角色体重", &Config::Gameplay.ActionSettings.bVoreWeightGain, T3);
                ImGuiEx::CheckBox("体内丸吞随从/玩家", &Config::Gameplay.ActionSettings.bDVDoEndoOnTeam, T6);

                ImGui::Spacing();
            }
        }

		//----- Grab Settings

        ImUtil_Unique
		{

            PSString T1 = "Toggle whether initial grab is hostile\n"
                          "- true = it will start combat on grab\n"
                          "- false = NPC 不会主动开战";
            

            PSString T2 = "Modify the placement of actors during Kiss Vore.\n"
                          "偏移量受体型差影响。";

            if (ImGui::CollapsingHeader("抓取设置", ImUtil::HeaderFlagsDefaultOpen)) {

                ImGuiEx::CheckBox("初始抓取为敌对", &Config::Gameplay.ActionSettings.bGrabStartIsHostile, T1);

                ImGui::Spacing();

                ImGui::Text("抓取互动：亲吻丸吞偏移");
                ImGuiEx::SliderF("Up/Down", &Config::Gameplay.ActionSettings.fGrabPlayVoreOffset_Z, -15.0f, 15.0f, T2, "%.2f");

                ImGui::Spacing();
            }

        }

        //----- Hug Settings

        ImUtil_Unique
		{

            PSString T0 = "Toggle whether non lethal hug actions\n"
			              "例如拥抱治疗或拥抱缩小，是否应引发战斗。";

            PSString T1 = "Toggle whether after hug healing to full HP\n"
                          "The held actor should be let go.\n"
			              "仅适用于玩家和随从。";

            if (ImGui::CollapsingHeader("拥抱设置", ImUtil::HeaderFlagsDefaultOpen)) {

                ImGuiEx::CheckBox("非致命拥抱视为敌对", &Config::Gameplay.ActionSettings.bNonLethalHugsHostile, T0);
                ImGui::SameLine();
                ImGuiEx::CheckBox("拥抱治疗在满血时停止", &Config::Gameplay.ActionSettings.bHugsStopAtFullHP, T1);

            	ImGui::Spacing();
            }
        }

        ImUtil_Unique
		{

            if (ImGui::CollapsingHeader("双峰设置", ImUtil::HeaderFlagsDefaultOpen)) {

                PSString T1 = "Modify the placement of actors during cleavage actions.\n"
                              "上/下 | 前/后";

                ImGuiEx::SliderF2("放置偏移量", &Config::Gameplay.ActionSettings.f2CleavageOffset.at(0), -15.0f, 15.0f, T1, "%.2f");
                ImGui::Spacing();
            }
        }
	}
}