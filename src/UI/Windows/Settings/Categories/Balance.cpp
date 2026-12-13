#include "UI/Windows/Settings/Categories/Balance.hpp"

#include "UI/Core/ImUtil.hpp"

#include "UI/Controls/CheckBox.hpp"
#include "UI/Controls/Slider.hpp"
#include "UI/Controls/ToolTip.hpp"
#include "UI/Controls/ComboBox.hpp"
#include "UI/Controls/ConditionalHeader.hpp"

#include "Managers/MaxSizeManager.hpp"
#include "Config/Config.hpp"

#include "UI/Controls/Text.hpp"


namespace GTS {

	CategoryBalance::CategoryBalance() {
		m_name = "Balance";
	}

    void CategoryBalance::DrawLeft() {

        ImUtil_Unique 
		{

            PSString T0 = "启用/禁用平衡模式。";
            PSString T1 = "若启用平衡模式，所有体型增益的惩罚倍率。";
            PSString T2 = "随时间缩小倍率，战斗内外均有效。 ";
            PSString T3 = "战斗中，将上述缩小修正值乘以此倍率。";
            PSString T4 = "影响受击时损失的体型量。";

            PSString THelp = "Balance mode makes it harder to gain size in general.\n"
                             "- Size-related damage scaling is reduced\n"
                             "- You constantly shrink on hit and out of combat.\n\n"
                             "- All attribute bonuses are 50%% weaker, and some configuration options are disabled.\n"
                             "- 启用平衡模式时，无法跳过任务。";

            if (ImGui::CollapsingHeader("平衡模式", ImUtil::HeaderFlagsDefaultOpen)) {

                ImGuiEx::HelpText("什么是平衡模式", THelp);
                ImGuiEx::CheckBox("启用平衡模式", &Config::Balance.bBalanceMode, T0);

                ImGui::BeginDisabled(!Config::Balance.bBalanceMode);

                ImGuiEx::SliderF("体型增长惩罚", &Config::Balance.fBMSizeGainPenaltyMult, 1.0f, 10.0f, T1, "%.2fx");
                ImGuiEx::SliderF("缩小速率", &Config::Balance.fBMShrinkRate, 0.01f, 10.0f, T2, "%.2fx");
                ImGuiEx::SliderF("战斗中缩小速率", &Config::Balance.fBMShrinkRateCombat, 0.01f, 1.0f, T3, "%.2fx");
                ImGuiEx::SliderF("受击缩小", &Config::Balance.fBMShrinkOnHitMult, 0.01f, 2.0f, T4, "%.2fx");

                ImGui::EndDisabled();

                ImGui::Spacing();
            }
        }


        ImUtil_Unique 
		{

            PSString T0 = "Controls how much character size affects movement speed.\n"
            "\n"
            "- Lower values increase movement speed, but may cause foot sliding (ice skating).\n"
            "- Higher values better match model movement, but make large characters move slower.\n"
            "\n"
            "默认：1.0（推荐）";

            if (ImGui::CollapsingHeader("移动速度", ImUtil::HeaderFlagsDefaultOpen)) {

                {
                    ImGui::Text("移动速度缩放");
                    ImGuiEx::SliderF("体型影响", &Config::Balance.fSizeSpeedPercentage, 0.3f, 1.0f, T0, "%.2fx");
                }

                ImGui::Spacing();
            }
        }
        ImUtil_Unique 
		{

            PSString T0 = "Controls how much character size affects animation speed.\n"
            "默认：1.0（推荐）";

            if (ImGui::CollapsingHeader("动画速度", ImUtil::HeaderFlagsDefaultOpen)) {

                {
                    ImGui::Text("动画速度缩放");
                    ImGuiEx::SliderF("体型影响", &Config::Balance.fAnimSpeedInfluence, 0.1f, 1.0f, T0, "%.2fx");
                }

                ImGui::Spacing();
            }
        }

    	// ---- Misc

        ImUtil_Unique 
		{

            PSString T0 = "切换玩家是否承受友方体型相关伤害。";
            PSString T1 = "切换随从是否承受友方体型相关伤害。";
            PSString T2 = "切换玩家和随从是否会因他人的体型而踉跄/布娃娃化。";
            PSString T3 = "切换其他 NPC 是否会因他人的体型而踉跄 / 进入布娃娃状态。";

            if (ImGui::CollapsingHeader("杂项设置", ImUtil::HeaderFlagsDefaultOpen)) {

                {
                    ImGui::Text("友方体型伤害免疫");
                    ImGuiEx::CheckBox("适用于玩家", &Config::Balance.bPlayerFriendlyImmunity, T0);
                    ImGui::SameLine();
                    ImGuiEx::CheckBox("适用于随从", &Config::Balance.bFollowerFriendlyImmunity, T1);
                }

                ImGui::Spacing();

                {

                    ImGui::Text("基于体型的踉跄");
                    ImGuiEx::CheckBox("允许", &Config::Balance.bAllowOthersStagger, T3);
                    ImGui::SameLine();
                    ImGuiEx::CheckBox("允许友方", &Config::Balance.bAllowFriendlyStagger, T2);

                }

                ImGui::Spacing();
            }
        }

		ImUtil_Unique
        {

            PSString T1 = "Enable sharing of some player aquired perks with followers if they don't already have them.\n"
                          "（影响最大体型的技能不共享）";

            if (ImGui::CollapsingHeader("技能", ImUtil::HeaderFlagsDefaultOpen)) {
            	ImGuiEx::CheckBox("与随从共享技能", &Config::Balance.bSharePerks, T1);
                ImGui::Spacing();
            }
        }
    }

    void CategoryBalance::DrawRight() {

        ImUtil_Unique 
		{

            PSString T0 = "更改所有体型增长所使用的公式。";
            PSString T1 = "调整所有体型增长与缩小的全局倍率。";

            PSString THelp = "Size gain mode defines the way you gain maximum size.\n"
        					 "In normal mode the maximum size you can grow to is defined by:\n"
							 "Current perks, GTS skill level, player level, and essense absorbed (through potions or by killing dragons while having a perk) and how far you are into the quest.\n"
        					 "In \"Mass Based\" mode your maximum size is determiend by how many things you have absorbed/eaten/etc...\n"
        					 "Mass based mode starts off at 1.0x scale and will allow you to grow up to your normal maximum skill based scale\n"
                             "(or if you have the perk to whatever you set max scale to) once you've absorbed enough things";

            if (ImGui::CollapsingHeader("体型选项", ImUtil::HeaderFlagsDefaultOpen)) {

                ImGuiEx::HelpText("What is this", THelp);

                if (ImGuiEx::ComboEx<LSizeMode_t>("体型增长模式", Config::Balance.sSizeMode, T0)) {
                    if (Config::Balance.sSizeMode == "kNormal") Config::Balance.fSpellEfficiency = 0.55f;
                    if (Config::Balance.sSizeMode == "kMassBased") Config::Balance.fSpellEfficiency = 0.33f;
                }

                ImGuiEx::SliderF("效率倍率", &Config::Balance.fSpellEfficiency, 0.1f, 1.0f, T1, "%.2fx");

                ImGui::Spacing();
            }
        }

        ImUtil_Unique 
		{

            PSString THelp = "Maximal Size isn't always determined only by these sliders\n"
                             "It is further affected by:\n"
                             "- Game Scale (SetScale)\n"
                             "- 自然体型";

        	const bool HasPerk = Runtime::HasPerk(PlayerCharacter::GetSingleton(), Runtime::PERK.GTSPerkColossalGrowth);
            const bool Unlock = Persistent::UnlockMaxSizeSliders.value;

            std::string DisableReason = "";
            if (Config::Balance.bBalanceMode) {
                DisableReason += "平衡模式已启用";
            }
            else if (!HasPerk) {
                DisableReason += "缺少技能：“庞然增长”";
            }
            else if (!Unlock) {
                DisableReason += "需要使用控制台命令 'gts unlimited'";
            }

            if (ImGuiEx::ConditionalHeader("体型上限", DisableReason, HasPerk && Unlock && !Config::Balance.bBalanceMode)) {
                constexpr float Max = 255.0f;
                constexpr float Min = 0.0f;
                constexpr float InfSentinel = 1'000'000.0f;

                const bool IsMassBased = Config::Balance.sSizeMode == "kMassBased";
                const float MassLimit = get_max_scale(PlayerCharacter::GetSingleton());

                ImGuiEx::HelpText("最大体型如何决定", THelp);

                {   // Player Size
                    float* Scale = &Config::Balance.fMaxPlayerSizeOverride;

                    const bool StoredInf = *Scale >= (Max - 5.0f);
                    const bool StoredAuto = *Scale <= (Min + 0.1000f);

                    float UIValue = StoredInf ? Max : (StoredAuto ? Min : *Scale);

                    std::string _Frmt;
                    if (StoredInf) {
                        _Frmt = "Infinite";
                    }
                    else if (StoredAuto) {
                        float SkillBasedLimit = MassMode_GetValuesForMenu(PlayerCharacter::GetSingleton());
                        if (IsMassBased) {
                            _Frmt = fmt::format("基于质量 [{:.2f}x] 最大 [{:.2f}x]", MassLimit, SkillBasedLimit);
                        }
                        else {
                            _Frmt = fmt::format("基于技能 [{:.2f}x]", SkillBasedLimit);
                        }
                    }
                    else {
                        _Frmt = "%.1fx";
                    }

                    std::string ToolTip = fmt::format(
                        "Change the maximum player size\n"
                        "Higher than {:.0f}x scale disables the limit entirely\n"
                        "为 0.0x 时，上限取决于你的技能等级和已点技能。",
                        Max - 5.0f
                    );

                    const bool Changed = ImGuiEx::SliderF("玩家体型上限", &UIValue, Min, Max, ToolTip.c_str(), _Frmt.c_str());

                    if (Changed) {
                        const bool WantsInf = UIValue >= (Max - 5.0f);
                        const bool WantsAuto = UIValue <= (Min + 0.1000f);

                        if (WantsInf) {
                            *Scale = InfSentinel;
                        }
                        else if (WantsAuto) {
                            *Scale = 0.0f;
                        }
                        else {
                            *Scale = UIValue;
                        }
                    }
                    else {
                        if (StoredInf) {
                            *Scale = InfSentinel;
                        }
                        else if (StoredAuto) {
                            *Scale = 0.0f;
                        }
                    }
                }

                {   // Max Follower Size
                    float* Scale = &Config::Balance.fMaxFollowerSize;

                    const bool StoredInf = *Scale >= (Max - 5.0f);
                    const bool StoredAuto = *Scale <= (Min + 0.1000f);

                    float UIValue = StoredInf ? Max : (StoredAuto ? Min : *Scale);

                    std::string _Frmt;
                    if (StoredInf) {
                        _Frmt = "Infinite";
                    }
                    else if (StoredAuto) {
                        _Frmt = IsMassBased ? "基于质量" : "按技能";
                    }
                    else {
                        _Frmt = "%.1fx";
                    }

                    std::string ToolTip = fmt::format(
                        "Change the maximum follower size\n"
                        "Higher than {:.0f}x scale disables the limit entirely\n"
                        "倍率为 0.0x 时，上限将基于随从的 GTS 等级与技能。",
                        Max - 5.0f
                    );

                    const bool Changed = ImGuiEx::SliderF("随从最大体型", &UIValue, Min, Max, ToolTip.c_str(), _Frmt.c_str());

                    if (Changed) {
                        const bool WantsInf = UIValue >= (Max - 5.0f);
                        const bool WantsAuto = UIValue <= (Min + 0.1000f);

                        if (WantsInf) {
                            *Scale = InfSentinel;
                        }
                        else if (WantsAuto) {
                            *Scale = 0.0f;
                        }
                        else {
                            *Scale = UIValue;
                        }
                    }
                    else {
                        if (StoredInf) {
                            *Scale = InfSentinel;
                        }
                        else if (StoredAuto) {
                            *Scale = 0.0f;
                        }
                    }
                }

                {   // Other NPC Max Size
                    float* Scale = &Config::Balance.fMaxOtherSize;

                    const bool StoredInf = *Scale >= (Max - 5.0f);
                    const bool StoredAuto = *Scale <= (Min + 0.1000f);

                    float UIValue = StoredInf ? Max : (StoredAuto ? Min : *Scale);

                    std::string _Frmt;
                    if (StoredInf) {
                        _Frmt = "Infinite";
                    }
                    else if (StoredAuto) {
                        _Frmt = IsMassBased ? "基于质量" : "按技能";
                    }
                    else {
                        _Frmt = "%.1fx";
                    }

                    std::string ToolTip = fmt::format(
                        "Change the maximum size for non-follower NPCs\n"
                        "Higher than {:.0f}x scale disables the limit entirely\n"
                        "0.0x体型时上限基于NPC的GTS等级与技能。",
                        Max - 5.0f
                    );

                    const bool Changed = ImGuiEx::SliderF("NPC 最大体型", &UIValue, Min, Max, ToolTip.c_str(), _Frmt.c_str());

                    if (Changed) {
                        const bool WantsInf = UIValue >= (Max - 5.0f);
                        const bool WantsAuto = UIValue <= (Min + 0.1000f);

                        if (WantsInf) {
                            *Scale = InfSentinel;
                        }
                        else if (WantsAuto) {
                            *Scale = 0.0f;
                        }
                        else {
                            *Scale = UIValue;
                        }
                    }
                    else {
                        if (StoredInf) {
                            *Scale = InfSentinel;
                        }
                        else if (StoredAuto) {
                            *Scale = 0.0f;
                        }
                    }
                }

                ImGui::Spacing();
            }

        }

        // ---- Multipiers
        ImUtil_Unique {
            PSString T0 = "Decreases Health Regeneration, making enemies easier to damage\n"
                        "- Needed because at large sizes, enemies can outheal the damage they receive\n"
                        "- Reduces healing received from passive health regen based on the size\n"
                        "- 影响所有NPC，但不影响玩家";

            PSString T1 = "Decreases Health Regeneration for the Player\n"
                        "- Reduces healing received from passive health regen based on the player's current size\n"
                        "- 仅影响玩家";
            if (ImGui::CollapsingHeader("根据体型降低治疗效果", ImUtil::HeaderFlagsDefaultOpen)) {
                ImGuiEx::CheckBox("Enemies/Followers", &Config::Balance.bReducedHealthRegeneration_NPC, T0);
                ImGui::SameLine();
                ImGuiEx::CheckBox("玩家", &Config::Balance.bReducedHealthRegeneration_PC, T1);
            }
        }
        ImUtil_Unique 
		{

            PSString T0 = "改变体型相关动作造成的伤害量。";
            PSString T1 = "更改普通近战与魔法攻击获得的伤害提升量。";
            PSString T2 = "调整获得体型相关经验的速度。";
            PSString T3 = "根据你的体型，改变所获得的负重上限增量。";
            PSString T4 = "Changes size-based damage scaling to be less powerful.\n"
                        "- By default, damage scales linearly with size difference\n"
                        "- When enabled, scaling becomes non-linear\n"
                        "- 体型差越大，伤害仍会越高，但收益会逐渐递减";
            

            if (ImGuiEx::ConditionalHeader("倍率", "平衡模式已启用", true)) {
                ImGuiEx::CheckBox("降低体型相关伤害缩放", &Config::Balance.bReducedSizeDamage, T4);
                ImGuiEx::SliderF("体型相关伤害倍率", &Config::Balance.fSizeDamageMult, 0.02f, 2.0f, T0, "%.2fx");
                ImGuiEx::SliderF("武器/魔法伤害倍率", &Config::Balance.fStatBonusDamageMult, 0.02f, 2.0f, T1, "%.2fx");
                ImGuiEx::SliderF("负重倍率", &Config::Balance.fStatBonusCarryWeightMult, 0.02f, 2.0f, T3, "%.2fx");
                ImGuiEx::SliderF("经验倍率", &Config::Balance.fExpMult, 0.02f, 5.0f, T2, "%.2fx");
            }
        }
    }
}
