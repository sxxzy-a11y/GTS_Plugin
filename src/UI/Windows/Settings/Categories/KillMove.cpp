#include "UI/Windows/Settings/Categories/KillMove.hpp"
#include "UI/Controls/CollapsingTabHeader.hpp"

#include "UI/Core/ImUtil.hpp"

#include "UI/Controls/CheckBox.hpp"
#include "UI/Controls/Slider.hpp"
#include "UI/Controls/ToolTip.hpp"
#include "UI/Controls/ComboBox.hpp"
#include "UI/Controls/ConditionalHeader.hpp"

#include "Managers/MaxSizeManager.hpp"
#include "Config/Config.hpp"

#include "UI/Controls/Text.hpp"

using namespace GTS;

namespace {
    void DrawAbsorb_Big() {
        ImUtil_Unique {
            PSString T0 = "决定镜头默认与 GTS 拉开多远的距离";
            PSString T1 = "根据目标的体型有多小，限制与巨娘之间距离的增幅";
            PSString T2 = "决定镜头的高度";
            PSString T3 = "设置镜头可根据敌人体型下移的最大量";
            PSString T4 = "决定对于没有所需骨骼的敌人（如生物），镜头所处的高度";
            ImGui::BeginDisabled(!Config::KillMove.bEnableKillMoves || Config::KillMove.bThirdPersonBreastKillMove);
            ImGuiEx::SliderF("远离巨女", &Config::KillMove.fBreastAbsorb_ForwardFromGTS_AtLarge, -100.0f, 100.0f, T0,"%.1f");
            ImGuiEx::SliderF("接近 GTS 上限", &Config::KillMove.fBreastAbsorb_ForwardFromGTS_AtLarge_Min, -100.0f, 100.0f, T1,"%.1f");
            ImGuiEx::SliderF("镜头焦点高度", &Config::KillMove.fBreastAbsorb_FocusHeightOffset_AtLarge, -100.0f, 100.0f, T2,"%.1f");
            ImGuiEx::SliderF("镜头焦点高度上限", &Config::KillMove.fBreastAbsorb_FocusHeightOffset_AtLarge_Min, -100.0f, 100.0f, T3,"%.1f");
            ImGuiEx::SliderF("镜头聚焦：生物", &Config::KillMove.fBreastAbsorb_FocusHeightOffset_NoBone, -100.0f, 100.0f, T4,"%.1f");
            ImGui::EndDisabled();
            ImGui::Spacing();
        }
    }
    void DrawAbsorb_Small() {
        ImUtil_Unique {
            PSString T0 = "决定镜头默认与 GTS 拉开多远的距离";
            PSString T1 = "根据目标的体型有多小，限制与巨娘之间距离的增幅";
            PSString T2 = "决定镜头的高度";
            PSString T3 = "设置镜头可根据敌人体型下移的最大量";
            PSString T4 = "决定对于没有所需骨骼的敌人（如生物），镜头所处的高度";
            ImGui::BeginDisabled(!Config::KillMove.bEnableKillMoves || Config::KillMove.bThirdPersonBreastKillMove);
            ImGuiEx::SliderF("远离巨女", &Config::KillMove.fBreastAbsorb_ForwardFromGTS_AtSmall, -100.0f, 100.0f, T0,"%.1f");
            ImGuiEx::SliderF("接近 GTS 上限", &Config::KillMove.fBreastAbsorb_ForwardFromGTS_AtSmall_Min, -100.0f, 100.0f, T1,"%.1f");
            ImGuiEx::SliderF("镜头焦点高度", &Config::KillMove.fBreastAbsorb_FocusHeightOffset_AtSmall, -100.0f, 100.0f, T2,"%.1f");
            ImGuiEx::SliderF("镜头焦点高度上限", &Config::KillMove.fBreastAbsorb_FocusHeightOffset_AtSmall_Min, -100.0f, 100.0f, T3,"%.1f");
            ImGui::EndDisabled();
            ImGui::Spacing();
        }
    }

    void DrawSuffocate_Big() {
        ImUtil_Unique {
            PSString T0 = "决定镜头默认与 GTS 拉开多远的距离";
            PSString T1 = "根据目标的体型有多小，限制与巨娘之间距离的增幅";
            PSString T2 = "决定 GTS 用手将小人从双峰间拉出后，镜头移开的距离";
            PSString T3 = "决定巨女用手从双峰间拉出小人之后，镜头的高度";
            PSString T4 = "Determines the height limit of camera after GTS pull a tiny out of her breasts with her hand";
            PSString T5 = "决定镜头的高度";
            PSString T6 = "决定对于没有所需骨骼的敌人（如生物），镜头所处的高度";
            ImGui::BeginDisabled(!Config::KillMove.bEnableKillMoves || Config::KillMove.bThirdPersonBreastKillMove);
            ImGuiEx::SliderF("远离巨女", &Config::KillMove.fBreastSuffocate_ForwardFromGTS_AtLarge, -100.0f, 100.0f, T0,"%.1f");
            ImGuiEx::SliderF("拉远：镜头距离", &Config::KillMove.fBreastSuffocate_PulledOutForwardOffset_AtLarge, -100.0f, 100.0f, T2,"%.1f");
            ImGuiEx::SliderF("拉出高度：", &Config::KillMove.fBreastSuffocate_PulledOutUpOffset, -100.0f, 100.0f, T3,"%.1f");
            ImGuiEx::SliderF("镜头焦点高度", &Config::KillMove.fBreastSuffocate_FocusHeightOffset_AtLarge, -100.0f, 100.0f, T5,"%.1f");
            ImGuiEx::SliderF("镜头聚焦：生物", &Config::KillMove.fBreastSuffocate_FocusHeightOffset_NoBone, -100.0f, 100.0f, T6,"%.1f");
            ImGui::EndDisabled();
            ImGui::Spacing();
        }
    }
    void DrawSuffocate_Small() {
        ImUtil_Unique {
            PSString T0 = "决定镜头默认与 GTS 拉开多远的距离";
            PSString T2 = "根据目标的体型有多小，限制与巨娘之间距离的增幅";
            PSString T3 = "决定 GTS 用手将小人从双峰间拉出后，镜头移开的距离";
            ImGui::BeginDisabled(!Config::KillMove.bEnableKillMoves || Config::KillMove.bThirdPersonBreastKillMove);
            ImGuiEx::SliderF("远离巨女", &Config::KillMove.fBreastSuffocate_ForwardFromGTS_AtSmall, -100.0f, 100.0f, T0,"%.1f");
            ImGuiEx::SliderF("镜头焦点高度", &Config::KillMove.fBreastSuffocate_FocusHeightOffset_AtSmall, -100.0f, 100.0f, T2,"%.1f");
            ImGuiEx::SliderF("拉远：镜头距离", &Config::KillMove.fBreastSuffocate_PulledOutForwardOffset_AtSmall, -100.0f, 100.0f, T3,"%.1f");
            ImGui::EndDisabled();
            ImGui::Spacing();
        }
    }
}

namespace GTS {
    CategoryKillMove::CategoryKillMove() {
        m_name = "处决动作";
    }

    void CategoryKillMove::DrawLeft() {
        ImUtil_Unique 
		{
            PSString T0 = "Enables or disables size-related Kill-Moves entirely\n"
                            "- Only the Player can trigger Kill-Moves\n"
                            "- 处决动作仅在第三人称视角下有效";

            PSString T1 = "Slows down the game to 0.025x speed during Breast Kill-Moves\n"
                        "This gives you enough time to manually adjust parameters for the best visual results\n"
                        "Only works when the GTS UI is not pausing the game\n"
                        "- 配置完成后别忘了关掉它";
            PSString THelp = "Size Kill-Moves are similar to vanilla Kill-Moves, but are designed for size-related actions\n"
                "They do not alter or interact with vanilla Kill-Moves in any way\n"
                "They are triggered based on predicted damage, size difference, and the enemy's position determined by Auto-Aim\n"
                "The prediction may be slightly inaccurate because we cannot reliably determine whether an attack will actually hit or miss the enemy\n"
                "因此可能会出现误触发";
            PSString THelp1 = "Configuration Mode slows down game time to 0.025x during Breast Kill-Moves\n"
                "It is needed because Breast Offsets are unique to each Player model\n"
                "With some models, the camera position may be too far from or too close to the character\n"
                "Which can cause clipping or poor positioning, requiring manual adjustments\n"
                "- To use this mode, you need to disable game pausing in the GTS UI\n"
                "- Navigate to the following section in GTS UI: \n"
                "- 界面 -> 界面设置 -> 禁用“暂停游戏”";

            if (ImGui::CollapsingHeader("体型处决技", ImUtil::HeaderFlagsDefaultOpen)) {
                ImGuiEx::HelpText("什么是体型处决技", THelp);
                ImGuiEx::HelpText("什么是配置模式", THelp1);
                ImGuiEx::CheckBox("启用基于体型的终结技【仅第三人称】", &Config::KillMove.bEnableKillMoves, T0);
                ImGui::BeginDisabled(Config::KillMove.bThirdPersonBreastKillMove);
                ImGuiEx::CheckBox("配置模式【仅第一人称】", &Config::KillMove.bConfigureMode, T1);
                ImGui::EndDisabled();
                ImGui::BeginDisabled(!Config::KillMove.bEnableKillMoves);
                ImGui::Spacing();
            }
            ImGui::EndDisabled();
        }

        ImUtil_Unique {
            PSString T0 = "启用或禁用胸部吸收/窒息处决动作的第三人称视角";
            if (ImGui::CollapsingHeader("胸部吸收/窒息视角", ImUtil::HeaderFlagsDefaultOpen)) {
                ImGui::BeginDisabled(!Config::KillMove.bEnableKillMoves);
                ImGuiEx::CheckBox("第三人称视角", &Config::KillMove. bThirdPersonBreastKillMove, T0);
                ImGui::Spacing();
            }
            ImGui::EndDisabled();
        }
        ImUtil_Unique {
            PSString T0 = "Chance of triggering a size-related killmove when the enemy is below the overkill size threshold\n"
                        "例如，当敌人可以被碾成肉泥时";
            PSString T1 = "敌人直接死于体型相关攻击时，触发体型相关处决的几率";
            ImGui::BeginDisabled(!Config::KillMove.bEnableKillMoves);
            if (ImGui::CollapsingHeader("处决动作概率", ImUtil::HeaderFlagsDefaultOpen)) {
                ImGuiEx::SliderF("虐杀时", &Config::KillMove.fKillMoveChance_Crush, 1.0f, 100.0f, T0, "%.1f%%");
                ImGuiEx::SliderF("击杀时", &Config::KillMove.fKillMoveChance_Death, 1.0f, 100.0f, T1, "%.1f%%");
                
                ImGui::Spacing();
            }
            ImGui::EndDisabled();
        }
    }
    void CategoryKillMove::DrawRight() {
        if (ImGui::CollapsingHeader("终结技镜头偏移量", ImUtil::HeaderFlagsDefaultOpen)) {
            static ImGuiEx::CollapsingTabHeader ActionHeader_Absorb (
                "双峰吸收偏移量",
                {
                    "大体型（>8x）",
                    "小体型（<8x）",
                }
            );
            if (ImGuiEx::BeginCollapsingTabHeader(ActionHeader_Absorb)) {
                // Content based on active tab
                switch (ActionHeader_Absorb.GetActiveTab()) {
                    case 0: DrawAbsorb_Big();           break;
                    case 1: DrawAbsorb_Small();         break;
                    default:                            break;
                }
            }
            ImGuiEx::EndCollapsingTabHeader(ActionHeader_Absorb);
            //-------------------------------------------------------------------------
            //
            //-------------------------------------------------------------------------
            static ImGuiEx::CollapsingTabHeader ActionHeader_Suffocate (
                "胸部窒息偏移",
                {
                    "大体型（>8x）",
                    "小体型（<8x）",
                }
            );
            if (ImGuiEx::BeginCollapsingTabHeader(ActionHeader_Suffocate)) {
                // Content based on active tab
                switch (ActionHeader_Suffocate.GetActiveTab()) {
                    case 0: DrawSuffocate_Big();            break;
                    case 1: DrawSuffocate_Small();          break;
                    default:                                break;
                }
            }
            ImGuiEx::EndCollapsingTabHeader(ActionHeader_Suffocate);
            ImGui::Spacing();
        }
        
    }
}