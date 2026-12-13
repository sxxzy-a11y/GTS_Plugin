#include "UI/Windows/Settings/Categories/Gameplay.hpp"

#include "UI/Core/ImUtil.hpp"

#include "UI/Controls/CheckBox.hpp"
#include "UI/Controls/ComboBox.hpp"
#include "UI/Controls/ConditionalHeader.hpp"
#include "UI/Controls/Slider.hpp"

#include "Config/Config.hpp"

#include "UI/GTSMenu.hpp"
#include "UI/Controls/CollapsingTabHeader.hpp"
#include "UI/Controls/Text.hpp"

namespace GTS {

    void CategoryGameplay::GameModeOptions(GameplayActorSettings_t* a_Settings, bool a_isPlayer) {

        PSString T0 = "Select the game mode\n\n"
                      "Basic:\n"
                      "- Grow: Slowly grow to your size limit.\n"
                      "- Shrink: Slowly shrink back to your natural scale.\n"
                      "- Combat Growth: Grow during combat and shrink outside of combat back to your natural scale.\n"
                      "- Slow Combat Growth: Slowly grow during combat and retain any size gained.\n\n"
                      "Curses:\n"
                      "- Curse of Growth: You will continiously grow in size like \"Grow\" but in spurts of varying strength up until the specified scale limit which you can change below.\n"
                      "- Curse of the Giantess: You will rapidly grow to the specified size if you are smaller. Spells like \"Restore Size\" will not shrink you below this size.\n"
                      "- Curse of Diminishing: When not in combat or when not performing any giantess actions. You will slowly shrink to the target scale if too large.\n"
                      "- Size Locked: Combines the effects of both curses. You will grow to the specified size and slowly shrink back to it if larger.\n";
    				  "- Level Locked: Acts like \"Curse of the Giantess\" with the minimum size being dependent on either game level or GTS Skill level.\n\n"
		              "Note: Most gamemodes require you to have the colossal growth perk before being able to use them.";

        PSString T1 = "Modify the amount grown or shrunk each tick.\n"
    	              "增长速率 | 缩小速率";

        PSString T3 = "设置“增长诅咒”游戏模式的最大体型";

        PSString T4 = "Multiply the size-gain rate by 25%% of your current size.\n"
                      "增益在体型达到 10x 时封顶。";

        PSString T5 = "Set the target scale to grow/shrink to when using the following game modes:\n\n"
                      "- Curse of the Giantess\n"
                      "- Curse of the Diminishing\n"
                      "- 体型已锁定";

        PSString T6 = "Change how often the curse effects should be applied.\n"
                      "你选择的值每次都会有 +/- 10%% 的偏移。";

        PSString T7 = "使用 GTS 技能等级而非普通等级来计算目标体型比例。";
        PSString T8 = "切换是否同时缩小回目标体型。";
                      


        const bool hasPerk = Runtime::HasPerk(PlayerCharacter::GetSingleton(), Runtime::PERK.GTSPerkColossalGrowth);

        ImGuiEx::ComboExFiltered<LActiveGamemode_t>("游戏模式", a_Settings->sGameMode, [hasPerk](LActiveGamemode_t val) {
	            constexpr std::array perkGated = {
	            	LActiveGamemode_t::kGrow,
                    LActiveGamemode_t::kShrink,
                    LActiveGamemode_t::kCombatGrowth,
                    LActiveGamemode_t::kSlowCombatGrowth,
                    LActiveGamemode_t::kCurseOfGrowth,
                    LActiveGamemode_t::kCurseOfTheGiantess,
                    LActiveGamemode_t::kCurseOfDiminishing,
                    LActiveGamemode_t::kSizeLocked
	            };
	            return !hasPerk && std::ranges::contains(perkGated, val);
	        },
	        nullptr,  // nothing hidden
	        T0
        );

		auto currentMode = magic_enum::enum_cast<LActiveGamemode_t>(a_Settings->sGameMode);

        ImGui::BeginDisabled(a_Settings->sGameMode == "kNone");

        ImGui::Spacing();
        static std::array const pTemp = { &a_Settings->fGrowthRate, &a_Settings->fShrinkRate };
        

        if (currentMode.has_value()) {

            const bool CurseModes = currentMode.value() == LActiveGamemode_t::kCurseOfGrowth      ||
                                    currentMode.value() == LActiveGamemode_t::kCurseOfTheGiantess ||
                                    currentMode.value() == LActiveGamemode_t::kCurseOfDiminishing ||
                                    currentMode.value() == LActiveGamemode_t::kSizeLocked         ||
                                    currentMode.value() == LActiveGamemode_t::kLevelLocked;

            const bool UsesMultiplier = !CurseModes;
			

            const bool LevelLocked = currentMode.value() == LActiveGamemode_t::kLevelLocked;

            ImGui::Spacing();

        	ImGuiEx::SliderF2("增长/缩小速率", pTemp.at(0), 0.001f, 0.2f, T1, "%.3fx");

            if (UsesMultiplier) {
                ImGuiEx::CheckBox("倍率系数", &a_Settings->bMultiplyGrowthrate, T4);
            }

            if (CurseModes) {
                ImGuiEx::SliderF("更新间隔", &a_Settings->fGameModeUpdateInterval, 1.0f, 60.0f, T6, "Every %.2f Seconds");
            }

            if (currentMode.value() == LActiveGamemode_t::kCurseOfTheGiantess ||
                currentMode.value() == LActiveGamemode_t::kCurseOfDiminishing ||
                currentMode.value() == LActiveGamemode_t::kSizeLocked){
                ImGuiEx::SliderF("成长上限诅咒", &a_Settings->fCurseGrowthSizeLimit, 1.1f, 50.0f, T3, "%.2fx");
                ImGuiEx::SliderF("目标体型比例", &a_Settings->fCurseTargetScale, 0.5f, 5.0f, T5, "%.2fx");
            }
            else if (LevelLocked) {

                if (a_isPlayer) {
                    Actor* Target = PlayerCharacter::GetSingleton();
                    float natScale = get_natural_scale(PlayerCharacter::GetSingleton());
                    float TargetScale = natScale + ((a_Settings->bUseGTSSkill ? GetGtsSkillLevel(Target) : Target->GetLevel()) * a_Settings->fScalePerLevel);
                    ImGui::Text("%s's Minimum Scale Will Be: %.2fx", Target->GetName(), TargetScale);
                }
                else {
                    for (const auto& teammate : GTSMenu::WindowManager->GetCachedTeamMateList()) {
                        float natScale = get_natural_scale(teammate);
                    	float TargetScale = natScale + ((a_Settings->bUseGTSSkill ? GetGtsSkillLevel(teammate) : teammate->GetLevel()) * a_Settings->fScalePerLevel);
                        ImGui::PushID(teammate);
                        ImGui::Text("%s's Minimum Scale Will Be: %.2fx", teammate->GetName(), TargetScale);
                        ImGui::PopID();
                    }
                }

                ImGuiEx::SliderF("每级体型增量", &a_Settings->fScalePerLevel, 0.0001f, 0.2f, "每级体型增长", "每级增加 %.4fx");
                ImGuiEx::CheckBox("使用 GTS 技能等级", &a_Settings->bUseGTSSkill, T7);
                ImGuiEx::CheckBox("缩回原样", &a_Settings->bLLShrinkBackDown, T8);
            }
        }

        ImGui::EndDisabled();
        ImGui::Spacing();
    }

    CategoryGameplay::CategoryGameplay() {
	    m_name = "Gameplay";
    }

    void CategoryGameplay::DrawLeft() {


        //----- Perk Settings

        ImUtil_Unique 
    	{

            if (ImGui::CollapsingHeader("技能设置", ImUtil::HeaderFlagsDefaultOpen)) {

                const bool PerkCondCrush = Runtime::HasPerk(PlayerCharacter::GetSingleton(), Runtime::PERK.GTSPerkGrowthDesire);
                const bool PerkCondHit = Runtime::HasPerk(PlayerCharacter::GetSingleton(), Runtime::PERK.GTSPerkHitGrowth);
                const bool PerkCondAtribCap = Runtime::HasPerk(PlayerCharacter::GetSingleton(), Runtime::PERK.GTSPerkGrowthDesire);

                PSString T1 = "Upon crushing someone: Grow in size.\n"
                              "同时适用于玩家与随从。";

                PSString T2 = "On being hit: Grow in size.\n"
                              "同时适用于玩家与随从。";

                PSString T3 = "By default, the maximum amount of bonus attributes per player level is 2.\n"
                              "你可以在这里调整它的倍率。";

                PSString T4 = "受击时获得体型的倍率，来自“受击成长”技能";

                const std::string tGrowOnCrush = fmt::format("Grow On Crush {}", (!PerkCondCrush ? "[缺少技能]" : ""));
                ImGuiEx::CheckBox(tGrowOnCrush.c_str(), &Config::Gameplay.bEnableCrushGrowth, T1, !PerkCondCrush);

                ImGui::SameLine();

                const std::string tGrowOnHit = fmt::format("Grow On Hit {}", (!PerkCondHit ? "[缺少技能]" : ""));
                ImGuiEx::CheckBox(tGrowOnHit.c_str(), &Config::Gameplay.bEnableGrowthOnHit, T2, !PerkCondHit);

                const char* tGrowOnHitPower = (!PerkCondHit ? "[缺少技能]" : "%.2fx");
                ImGuiEx::SliderF("受击成长强度", &Config::Gameplay.fHitGrowthPower, 0.01f, 3.0f, T4, tGrowOnHitPower, !PerkCondHit);

                const char* tSizeConfFMT = (!PerkCondAtribCap ? "[缺少技能]" : "%.2fx");
                ImGuiEx::SliderF("完全同化属性上限", &Config::Gameplay.fFullAssimilationLevelCap, 0.1f, 5.0f, T3, tSizeConfFMT, !PerkCondAtribCap);

                ImGui::Spacing();
            }
        }

    	//----- Armor Stripping

        ImUtil_Unique 
    	{

            if (ImGui::CollapsingHeader("剥除护甲", ImUtil::HeaderFlagsDefaultOpen)) {

                PSString T1 = "Enable/disable the automatic unequipping of clothing/armor when large enough.\n"
                              "Applies to both the player and followers.\n"
                              "This system works based on size thresholds.\n"
                              "每剥下一件护甲，移除下一件护甲所需的体型就会增加。";

                PSString T2 = "设置开始卸下衣物/护甲部件的体型阈值。";
                PSString T3 = "设置卸下全部衣物/护甲的体型比例阈值。";

                ImGuiEx::CheckBox("启用卸甲", &Config::Gameplay.bClothTearing, T1);

                ImGui::BeginDisabled(!Config::Gameplay.bClothTearing);
                ImGuiEx::SliderF("起始阈值", &Config::Gameplay.fClothRipStart, 1.1f, 2.5f, T2, "%.2fx");
                ImGuiEx::SliderF("全部卸下阈值", &Config::Gameplay.fClothRipThreshold, Config::Gameplay.fClothRipStart + 0.1f, 3.5f, T3, "%.2fx",false, true);
                ImGui::EndDisabled();

                ImGui::Spacing();
            }
        }

    	//----- Size Effects

        ImUtil_Unique 
    	{

            if (ImGui::CollapsingHeader("体型效果", ImUtil::HeaderFlagsDefaultOpen)) {

                PSString T1 = "当体型足够大时，脚步或体型相关动作会击飞带物理效果的物品。";

                PSString T2 = "Apply the physics hit impulse to objects outside of the current cell.\n"
                              "Beware: This is computationally very heavy. Hence the existence of this toggle.\n"
                              "如果你遇到 FPS 下降，可尝试禁用此项。";

                PSString T3 = "启用尘土、镜头震动/轰鸣等效果。";

                ImGuiEx::CheckBox("投射物体", &Config::Gameplay.bLaunchObjects, T1);
                ImGui::SameLine();
                ImGuiEx::CheckBox("在所有区域启用", &Config::Gameplay.bLaunchAllCells, T2, !Config::Gameplay.bLaunchObjects);
                ImGuiEx::CheckBox("玩家尘土/震动效果", &Config::Gameplay.bPlayerAnimEffects, T3);
                ImGuiEx::CheckBox("随从尘土/震动效果", &Config::Gameplay.bNPCAnimEffects, T3);

                ImGui::Spacing();
            }
        }

        //----- Random Growth

        ImUtil_Unique 
    	{

            const bool HasPerk = Runtime::HasPerk(PlayerCharacter::GetSingleton(), Runtime::PERK.GTSPerkRandomGrowth);
            const bool BalancedMode = Config::Balance.bBalanceMode;
        	const char* Reason = "需要“愉悦成长”技能";

            if (ImGuiEx::ConditionalHeader("随机增长", Reason, HasPerk)) {

                PSString T1 = "Change how often the random growth should trigger.\n"
                              "Lower values = More often.\n"
                              "Higher values = Less often.\n"
                              "Set to 0.0 to disable it entirely.\n"
							  "注意：启用平衡模式时，倍率将锁定为 1.0x。不过仍可将其设为 0.0 来禁用。";

                PSString THelp = "Random Growth chance is decreased if your size is > than x1.5, up to 4 times decreased chance\n"
                                 "若你拥有“破界成长”技能，随机成长时有概率开始“大型成长”动画";

                const char* FmtBalance = BalancedMode ? "平衡模式（1.0x）" : "%.2fx";

                const char* Fmt1 = Config::Gameplay.GamemodePlayer.fRandomGrowthDelay != 0.0f ? FmtBalance : "Disabled";
                const char* Fmt2 = Config::Gameplay.GamemodeFollower.fRandomGrowthDelay != 0.0f ? FmtBalance : "Disabled";

                ImGuiEx::HelpText("关于随机成长", THelp);

                ImGuiEx::SliderF("玩家成长延迟", &Config::Gameplay.GamemodePlayer.fRandomGrowthDelay, 0.00f, 4.0f, T1, Fmt1);
                ImGuiEx::SliderF("随从成长延迟", &Config::Gameplay.GamemodeFollower.fRandomGrowthDelay, 0.00f, 4.0f, T1, Fmt2);

                ImGui::Spacing();
            }
        }
    }

    void CategoryGameplay::DrawRight() {

        static ImGuiEx::CollapsingTabHeader GameModeSettingsHeader(
            "替代游戏模式",
            {
                "玩家",
                "随从"
            }
        );

        bool shouldDisable = false;
        std::string Reason = "";
        if (Config::Balance.bBalanceMode) {
            shouldDisable = true;
            Reason = "平衡模式已启用";
        }

        {
            GameModeSettingsHeader.SetExtraInfo(Reason);
            GameModeSettingsHeader.SetDisabledState(shouldDisable);

            if (ImGuiEx::BeginCollapsingTabHeader(GameModeSettingsHeader)) {
                // Content based on active tab
                switch (GameModeSettingsHeader.GetActiveTab()) {
                    case 0: GameModeOptions(&Config::Gameplay.GamemodePlayer, true);    break;
                    case 1: GameModeOptions(&Config::Gameplay.GamemodeFollower, false); break;
                    default:                                                            break;
                }
            }

            ImGuiEx::EndCollapsingTabHeader(GameModeSettingsHeader);
        }

    }
}
