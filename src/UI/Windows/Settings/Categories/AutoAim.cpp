#include "UI/Windows/Settings/Categories/AutoAim.hpp"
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

namespace {
    void DrawCloseStompSettings() {
        PSString THelp = "Close stomp is a stomp type that is triggered when enemy is close to legs\n"
        "可以击中试图躲在脚下的敌人";
        PSString T0 = "[半径] 决定碰撞体的大小。";
        PSString T01 = "[半径] 决定碰撞体的大小。";
        PSString T1 = "【偏移量】初始目标搜索碰撞体的左右偏移。";
        PSString T2 = "[偏移] 初始目标搜索碰撞体的前后偏移。";
        ImGuiEx::HelpText("什么是近距离践踏", THelp);
        ImGuiEx::SliderF("践踏半径", &GTS::Config::AutoAim.fAimAssistP_Range_Stomp, 30.0f, 60.0f, T0, "%.2f");
        ImGuiEx::SliderF("侧向偏移量", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Foot, 0.0f, 30.0f, T1, "%.2f");
        ImGuiEx::SliderF("【强力】践踏半径", &GTS::Config::AutoAim.fAimAssistP_Range_Stomp_Strong, 30.0f, 60.0f, T0, "%.2f");
        ImGuiEx::SliderF("[潜行] 践踏半径", &GTS::Config::AutoAim.fAimAssistP_Range_Stomp_Sneak, 30.0f, 60.0f, T0, "%.2f");
        ImGuiEx::SliderF("[潜行] [R] 践踏前向偏移", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Stomp_Sneak_Forward_R, -60.0f, 60.0f, T2, "%.2f");
        ImGuiEx::SliderF("[潜行] [轻] 向前践踏偏移", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Stomp_Sneak_Forward_L, -60.0f, 60.0f, T2, "%.2f");
        ImGuiEx::SliderF("[潜行] 侧向偏移", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Stomp_Sneak_Side, 0.0f, 30.0f, T1, "%.2f");
        ImGui::Spacing();
    }

    void DrawFarStompSettings() {
        PSString THelp = "远距践踏是一种践踏变体，当敌人位于普通践踏范围之外时触发";
        PSString T0 = "[半径] 决定碰撞体的大小。";
        PSString T1 = "[半径] 决定强力版远距践踏的碰撞体大小";
        PSString T2 = "[偏移] 初始目标搜索碰撞体的前后偏移。";
        ImGuiEx::HelpText("什么是远距离践踏", THelp);
        ImGuiEx::SliderF("踩踏半径：", &GTS::Config::AutoAim.fAimAssistP_Range_FarStomp, 10.0f, 90.0f, T0, "%.2f");
        ImGuiEx::SliderF("[强力] 践踏半径：", &GTS::Config::AutoAim.fAimAssistP_Range_FarStomp_Strong, 10.0f, 90.0f, T1, "%.2f");
        ImGuiEx::SliderF("前向偏移：", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Foot_FarStomp, 0.0f, 75.0f, T2, "%.2f");
        ImGui::Spacing();
    }

    void DrawHandSlamSettings_Sneak() {
        PSString THelp = "Hand slam is a light stomp variation, but for the sneak state\n"
        "巨娘用手猛击地面";
        PSString T0 = "[半径] 决定碰撞体的大小。";
        PSString T1 = "【偏移量】初始目标搜索碰撞体的左右偏移。";
        PSString T2 = "[偏移] 初始目标搜索碰撞体的前后偏移。";
        ImGuiEx::HelpText("什么是潜行手掌拍击", THelp);
        ImGuiEx::SliderF("手掌拍击半径", &GTS::Config::AutoAim.fAimAssistP_Range_Hand_Sneak_Slam, 10.0f, 90.0f, T0, "%.2f");
        ImGuiEx::SliderF("[强力] 手掌拍击半径", &GTS::Config::AutoAim.fAimAssistP_Range_Hand_Sneak_Slam_Strong, 10.0f, 90.0f, T0, "%.2f");
        ImGuiEx::SliderF("侧向偏移量", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Hand_Sneak_Side, 5.0f, 60.0f, T1, "%.2f");
        ImGuiEx::SliderF("前向偏移", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Hand_Sneak_Forward, 0.0f, 70.0f, T2, "%.2f");
        ImGui::Spacing();
    }

    void DrawHandSlamSettings_Crawl() {
        PSString THelp = "Hand slam is a light stomp variation, but for the crawl state\n"
        "巨娘用手猛击地面";
        PSString T0 = "[半径] 决定碰撞体的大小。";
        "Default: 32.0";
        PSString T1 = "【偏移量】初始目标搜索碰撞体的左右偏移。";
        PSString T2 = "[偏移] 初始目标搜索碰撞体的前后偏移。";
        ImGuiEx::HelpText("什么是爬行拍掌", THelp);
        ImGuiEx::SliderF("[近距离] 手掌拍击半径", &GTS::Config::AutoAim.fAimAssistP_Range_Hand_Crawl_Close, 10.0f, 90.0f, T0, "%.2f");
        ImGuiEx::SliderF("[近距离] 侧向偏移", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Hand_Crawl_Side, 5.0f, 60.0f, T1, "%.2f");
        ImGuiEx::SliderF("【近距离】前向偏移量", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Hand_Crawl_Forward, 0.0f, 70.0f, T2, "%.2f");
        //--------------------
        ImGuiEx::SliderF("[远] 手掌拍击半径", &GTS::Config::AutoAim.fAimAssistP_Range_Hand_Crawl_Far, 10.0f, 100.0f, T0, "%.2f");
        ImGuiEx::SliderF("【远距离】侧向偏移量", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Hand_Crawl_Side_Far, 5.0f, 60.0f, T1, "%.2f");
        ImGuiEx::SliderF("[远距] 前向偏移", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Hand_Crawl_Forward_Far, 0.0f, 70.0f, T2, "%.2f");
        //---------------------
        ImGuiEx::SliderF("[强力] 手掌拍击半径", &GTS::Config::AutoAim.fAimAssistP_Range_Hand_Crawl_Strong, 10.0f, 100.0f, T0, "%.2f");
        ImGuiEx::SliderF("[重] 侧向偏移", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Hand_Crawl_Side_Strong, 5.0f, 60.0f, T1, "%.2f");
        ImGuiEx::SliderF("[强力] 前向偏移", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Hand_Crawl_Forward_Strong, 0.0f, 70.0f, T2, "%.2f");
        ImGui::Spacing();
    }

    void DrawSneakButtSlamSettings() {
        PSString THelp = "Butt Slam is a variation of strong stomp, it can be used in Sneak state\n"
        "当敌人位于巨娘的双腿或臀部下方时执行";
        PSString T0 = "[半径] 决定碰撞体的大小。";
        PSString T1 = "【偏移量】初始目标搜索碰撞体的左右偏移。";
        PSString T2 = "[偏移] 初始目标搜索碰撞体的前后偏移。";
        ImGuiEx::HelpText("什么是潜行臀部拍击", THelp);
        ImGuiEx::SliderF("半径", &GTS::Config::AutoAim.fAimAssistP_Range_ButtSlam, 20.0f, 75.0f, T0, "%.2f");
        ImGuiEx::SliderF("侧向偏移量", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Butt_Side, 5.0f, 25.0f, T1, "%.2f");
        ImGuiEx::SliderF("前向偏移", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Butt_Forward, 0.0f, 30.0f, T2, "%.2f");
        ImGui::Spacing();
    }

    void DrawBreastSlamSettings() {
        PSString THelp = "Breast Slam is a variation of strong stomp, it can be used in Crawling state\n"
        "当敌人位于巨女身体下方、手够不到时执行此动作";
        PSString T0 = "[半径] 决定碰撞体的大小。";
        PSString T1 = "【偏移量】初始目标搜索碰撞体的左右偏移。";
        PSString T2 = "[偏移] 初始目标搜索碰撞体的前后偏移。";
        ImGuiEx::HelpText("什么是胸部拍击", THelp);
        ImGuiEx::SliderF("半径", &GTS::Config::AutoAim.fAimAssistP_Range_BreastSlam, 20.0f, 90.0f, T0, "%.2f");
        ImGuiEx::SliderF("侧向偏移量", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Breasts_Side, 0.0f, 25.0f, T1, "%.2f");
        ImGuiEx::SliderF("前向偏移", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Breasts_Forward, -100.0f, 100.0f, T2, "%.2f");
        ImGuiEx::SliderF("宽度", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Breasts_Width, 0.0f, 75.0f, T1, "%.2f");
        ImGuiEx::SliderF("长度", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Breasts_Length, 0.0f, 100.0f, T2, "%.2f");
        ImGuiEx::SliderF("混合偏移", &GTS::Config::AutoAim.fAimAssistP_Value_Breasts_BlendOffset, -10.0f, 10.0f, T2, "%.2f");
        ImGui::Spacing();
    }

    void DrawKickSettings() {
        PSString THelp = "Kick is a type of size-action that can hit a lot of enemies at once\n"
        "[Standing] Type of kick performed when character isn't sneaking of crawling\n"
        "[手部横扫] 潜行或爬行时执行的踢击类型";
        PSString T0 = "[半径] 决定碰撞体的大小。";
        PSString T01 = "[半径] 决定潜行/爬行状态下的碰撞体大小。";
        PSString T1 = "[偏移] 初始目标搜索碰撞体的前后偏移。";
        PSString T2 = "[手部横扫偏移] 初始目标搜索碰撞体的前后偏移量。";
        ImGuiEx::HelpText("什么是踢击", THelp);
        ImGuiEx::SliderF("踢击半径", &GTS::Config::AutoAim.fAimAssistP_Range_Kick, 20.0f, 60.0f, T0, "%.2f");
        ImGuiEx::SliderF("[潜行] 踢击半径", &GTS::Config::AutoAim.fAimAssistP_Range_Kick_Sneak, 20.0f, 60.0f, T01, "%.2f");
        ImGuiEx::SliderF("【站立】前向偏移量", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Kick_Forward, 10.0f, 70.0f, T1, "%.2f");
        ImGuiEx::SliderF("[潜行] 前向偏移", &GTS::Config::AutoAim.fAimAssistP_OffsetDistance_Hand_Sneak_Forward_Sneak, 20.0f, 70.0f, T2, "%.2f");
        ImGui::Spacing();
    }
}


namespace GTS {

	CategoryAutoAim::CategoryAutoAim() {
		m_name = "Auto-Aim";
	}

    void CategoryAutoAim::DrawLeft() {

        ImUtil_Unique 
		{
            PSString T1 = "如果没有找到目标，则阻止远距践踏发生";

            PSString THelp = "Auto-Aim is designed to make size-based attacks smarter while reducing the number of required keybinds\n"
                    "It works with most basic size-related attacks, such as Stomps and Hand Slams\n"
                    "-The system first searches for the closest enemy\n"
                    "-It then determines which hand or foot is best suited for the attack\n"
                    "-If no enemy is found, a random attack is performed instead\n\n"

                    "Technical limitations:\n"
                    "-Unlike modern game engines, Skyrim does not provide a fully reverse-engineered Foot IK system\n"
                    "-Instead, Auto-Aim blends multiple animations together to approximate the desired attack\n"
                    "-This may occasionally produce imperfect results, but it is still more reliable than using fixed animations\n"
                    "-The blend amount is determined by the angle and distance between the player and the target\n"
                    "-Internally, Auto-Aim drives the GTS_StompBlend, GTS_StompBlend_X and GTS_StompBlend_Y animation variables\n"
                    "- 然后由此决定要执行的动画";
            PSString T2 = "When doing size-attacks: \n "
              "- Foot will continue to track enemy marked as an auto-aim target for the entire duration of attack \n"
              "- 有时可能导致动画出现奇怪的吸附";
            if (ImGui::CollapsingHeader("自动瞄准", ImUtil::HeaderFlagsDefaultOpen)) {
                ImGuiEx::HelpText("什么是自动瞄准", THelp);
                ImGuiEx::CheckBox("未命中时防止远距离践踏", &Config::AutoAim.bPreventFarStomps, T1);
                ImGuiEx::CheckBox("追踪敌人", &Config::AutoAim.bTrackEnemies, T2);
                ImGui::Spacing();
            }
        }

        ImUtil_Unique 
		{
            PSString THelp = 
            "- Dark Green: Origin point\n"
            "- Pink: Breast/Butt\n"
            "- Red: Close Stomp\n"
            "- Green: Far Stomp\n"
            "- Light Blue: Kicks\n"
            "- 绿色：命中敌人";
            PSString T0 = "启用或禁用自动瞄准范围及被瞄准敌人（如有）的可视化显示。";
            if (ImGui::CollapsingHeader("调试", ImUtil::HeaderFlagsDefaultOpen)) {
                ImGuiEx::HelpText("调试颜色含义", THelp);
                ImGuiEx::CheckBox("显示自动瞄准范围", &Config::AutoAim.bDebugAutoAim, T0);
                ImGui::Spacing();
            }
        }
        if (!Config::Hidden.IKnowWhatImDoing) {
            return;
        }
        // ---- Foot Attacks
        static ImGuiEx::CollapsingTabHeader ActionHeader_Foot (
            "攻击设置",
			{
				"[践踏] 近距离",
				"[践踏] 远距离",
                "【潜行】拍击",
				"[爬行] 拍击",
                "[潜行] 臀部拍击",
                "[胸部] 拍击",
                "[Kicks]",
			}
        );
        if (ImGuiEx::BeginCollapsingTabHeader(ActionHeader_Foot)) {
            // Content based on active tab
            switch (ActionHeader_Foot.GetActiveTab()) {
                case 0: DrawCloseStompSettings();           break;
                case 1: DrawFarStompSettings();             break;
                case 2: DrawHandSlamSettings_Sneak();       break;
                case 3: DrawHandSlamSettings_Crawl();       break;
                case 4: DrawSneakButtSlamSettings();        break;
                case 5: DrawBreastSlamSettings();           break;
                case 6: DrawKickSettings();                 break;
				default:                              	    break;
            }
        }
        ImGuiEx::EndCollapsingTabHeader(ActionHeader_Foot);
        
    }

    //Behavior settings
    void CategoryAutoAim::DrawRight() {
        ImUtil_Unique 
		{
            PSString T0 = "Use Rhomb Shape for colliders instead of Sphere\n"
            "这可能会产生更准确的混合结果，但可能会缩短自动瞄准的触发距离";
            if (ImGui::CollapsingHeader("碰撞体形状", ImUtil::HeaderFlagsDefaultOpen)) {
                ImGuiEx::CheckBox("使用菱形", &Config::AutoAim.bUseRhombShape, T0);
                
                ImGui::Spacing();
            }
        }
        ImUtil_Unique 
		{
            PSString T0 ="Reduces the priority of enemies located behind the Giantess.\n"
            "数值越高，自动瞄准就越不容易锁定你身后的敌人。";
            PSString T1 = "Reduces the priority of dead enemies.\n"
            "数值越大，自动瞄准越不容易锁定已死亡的敌人。";
            PSString T3 = "Multiplies the animation blend values used by Auto-Aim.\n"
            "数值越大，搜索碰撞体边缘的瞄准越准确。";
            PSString T4 = "控制未找到目标时，X 和 Z 动画混合值的随机程度。";
            if (ImGui::CollapsingHeader("自动瞄准行为设置", ImUtil::HeaderFlagsDefaultOpen)) {
                ImGuiEx::SliderF("位于目标后方时的惩罚", &Config::AutoAim.fAimAssistP_BackPenalty, 0.01f, 100.0f, T0, "%.2f");
                ImGuiEx::SliderF("死亡目标惩罚", &Config::AutoAim.fAimAssistP_DeadPenalty, 0.01f, 100.0f, T1, "%.2f");
                ImGuiEx::SliderF("自动瞄准混合倍率", &Config::AutoAim.fAimAssistP_AimMagnitudeMultiplier, 1.0f, 1.5f, T3, "%.2fx");
                ImGuiEx::SliderF("未命中时混合随机化", &Config::AutoAim.fAimAssistP_NoHitValueRandomRange, 0.0f, 1.0f, T4, "%.2fx");
                ImGui::Spacing();
            }
        }
    }
}
