#include "UI/Windows/Settings/Categories/AI.hpp"

#include "UI/Core/ImUtil.hpp"

#include "UI/Controls/CheckBox.hpp"
#include "UI/Controls/CollapsingTabHeader.hpp"
#include "UI/Controls/Slider.hpp"

#include "Config/Config.hpp"

#include "UI/Controls/Text.hpp"

namespace {

    using namespace GTS;

    void DrawAIAction_Vore() {

        PSString T0 = "允许开始丸吞动作。";
        PSString T1 = "设置开始丸吞动作的概率。";

        ImGuiEx::CheckBox("启用动作", &Config::AI.Vore.bEnableAction, T0);
        ImGuiEx::SliderF("开始概率", &Config::AI.Vore.fProbability, 1.0f, 100.0f, T1, "%.0f%%", !Config::AI.Vore.bEnableAction);
    }

    void DrawAIAction_Stomps() {

        PSString T0 = "站立时启用脚部践踏，潜行/爬行时启用手部拍击。";
        PSString T1 = "设置发起践踏动作的概率。";
        PSString T2 = "设置脚下践踏时执行研磨动画的概率";
        PSString T3 ="设置进行普通践踏时触发研磨动画的概率";

        ImGuiEx::CheckBox("启用动作", &Config::AI.Stomp.bEnableAction, T0);
        ImGuiEx::SliderF("开始概率", &Config::AI.Stomp.fProbability, 1.0f, 100.0f, T1, "%.0f%%",!Config::AI.Stomp.bEnableAction);
        ImGuiEx::SliderF("脚下践踏时研磨的概率", &Config::AI.Stomp.fUnderstompGrindProbability, 0.0f, 100.0f, T2, "%.0f%%", !Config::AI.Stomp.bEnableAction);
        ImGuiEx::SliderF("普通践踏时研磨概率", &Config::AI.Stomp.fStompGrindProbability, 0.0f, 100.0f, T3, "%.0f%%", !Config::AI.Stomp.bEnableAction);    
    }

    void DrawAIAction_KickSwipe() {

        PSString T0 = "启用站立时的踢击，或潜行/爬行时的手部横扫。";
        PSString T1 = "设置开始踢击或挥击动作的几率。";

        ImGuiEx::CheckBox("启用动作", &Config::AI.KickSwipe.bEnableAction, T0);
        ImGuiEx::SliderF("开始概率", &Config::AI.KickSwipe.fProbability, 1.0f, 100.0f, T1,"%.0f%%",!Config::AI.KickSwipe.bEnableAction);
            
    }

    void DrawAIAction_ThighSandwich() {

        PSString T0 = "启用大腿三明治动作。";
        PSString T1 = "设置开始大腿三明治动作的几率。";

        PSString T2 = "When a thigh sandwich action has started,\n"
			          "modify the time interval for attack attempts.\n"
			          "是否发起攻击，取决于下方设置的概率。";

        PSString T3 = "调整发动重击的概率。";
        PSString T4 = "调整开始轻击的概率。";
        PSString T5 = "调整进入臀部（研磨）模式的概率。";
        PSString T6 = "调整开始臀部重击的几率";
        PSString T7 = "调整开始臀部轻击的概率。";
        PSString T8 = "调整臀部模式中成长爆发的几率。";
        PSString T9 = "调整开始臀部研磨动作的概率。";
        PSString T10 = "调整退出臀部研磨状态的概率。";
        PSString T11 = "修改离开臀部模式、返回大腿三明治基础攻击状态的几率。";
        
        ImGuiEx::CheckBox("启用动作", &Config::AI.ThighSandwich.bEnableAction, T0);
    
        ImGui::BeginDisabled(!Config::AI.ThighSandwich.bEnableAction);
        {
            ImGuiEx::SliderF("开始概率", &Config::AI.ThighSandwich.fProbability, 1.0f, 100.0f, T1, "%.0f%%");
            ImGuiEx::SliderF("动作间隔", &Config::AI.ThighSandwich.fInterval, 1.0f, 5.0f, T2, "Every %.1f Second(s)");
            
            ImGui::Spacing();
            ImGui::Text("基础大腿夹击攻击");
        	
        	ImGuiEx::SliderF("重击概率", &Config::AI.ThighSandwich.fHeavyAttackPob, 0.0f, 100.0f, T3, "%.0f%%");
            ImGuiEx::SliderF("轻击概率", &Config::AI.ThighSandwich.fLightAttackProb, 0.0f, 100.0f, T4, "%.0f%%");

            ImGui::Spacing();
            ImGui::Text("臀部模式选项");

            ImGuiEx::SliderF("进入臀部模式的概率", &Config::AI.ThighSandwich.fEnterButtModeProb, 0.0f, 100.0f, T5, "%.0f%%");

            ImGuiEx::SliderF("臀部模式轻击概率", &Config::AI.ThighSandwich.fButtLAtkProb, 0.0f, 100.0f, T6, "%.0f%%");
            ImGuiEx::SliderF("臀部模式重击概率", &Config::AI.ThighSandwich.fButtHAtkProb, 0.0f, 100.0f, T7, "%.0f%%");

            ImGuiEx::SliderF("臀部模式增长几率", &Config::AI.ThighSandwich.fButtGrowProb, 0.0f, 100.0f, T8, "%.0f%%");

            ImGuiEx::SliderF("开始臀部研磨的几率", &Config::AI.ThighSandwich.fButtGrindStart, 0.0f, 100.0f, T9, "%.0f%%");
            ImGuiEx::SliderF("停止臀部研磨几率", &Config::AI.ThighSandwich.fButtGrindStop, 0.0f, 100.0f, T10, "%.0f%%");

            ImGuiEx::SliderF("退出臀部模式", &Config::AI.ThighSandwich.fButtExitProb, 0.0f, 100.0f, T11, "%.0f%%");

        }
        ImGui::EndDisabled();

    }

    void DrawAIAction_ThighCrush() {

        PSString T0 = "启用大腿碾压动作。";
        PSString T1 = "设置开始大腿碾压动作的概率。";

        PSString T2 = "When a thigh crush action has started\n"
                      "modify the time interval for attack attempts.\n"
                      "是否发起攻击，取决于下方设置的概率。";

        PSString T3 = "调整执行攻击的概率。";

        ImGuiEx::CheckBox("启用动作", &Config::AI.ThighCrush.bEnableAction, T0);

        ImGui::BeginDisabled(!Config::AI.ThighCrush.bEnableAction);
        {
            ImGuiEx::SliderF("开始概率", &Config::AI.ThighCrush.fProbability, 1.0f, 100.0f, T1, "%.0f%%");

            ImGui::Spacing();

            ImGuiEx::SliderF("动作间隔", &Config::AI.ThighCrush.fInterval, 1.0f, 10.0f, T2, "Every %.1f Second(s)");
            ImGuiEx::SliderF("攻击概率", &Config::AI.ThighCrush.fProbabilityHeavy, 0.0f, 100.0f, T3, "%.0f%%");

        }
        ImGui::EndDisabled();

    }

    void DrawAIAction_Hugs() {

        static const std::string HugsInfo = fmt::format(
            fmt::runtime(
				 "Hugs have following conditions to occur:\n"
	             "- Size Difference must be greater than x{:.2f}\n"
	             "- Size Difference must be less than x2.5\n\n"
	             "AI Hugs can happen only if these two conditions are met.\n"
	             "最大体型差可以通过拥抱技能提升。"
            ),
            GTS::Action_Hug
        );

        PSString T0 = "启用拥抱动作。";
        PSString T1 = "设置开始拥抱动作的概率。";
        PSString T2 = "允许随从对其他随从使用拥抱碾压。";
        PSString T3 = "允许随从对友好（非战斗状态）的 NPC 执行拥抱碾压动作。";
        PSString T5 = "设置拥抱某人时，尝试执行以下任一拥抱动作的时间间隔。";
        PSString T6 = "设置执行拥抱治疗动作的概率。";
        PSString T7 = "设置执行拥抱碾压动作的几率。";
        PSString T8 = "设置施展拥抱缩小动作的几率。";
        PSString T9 = "设置对随从/队友/玩家执行拥抱缩小的概率";
        PSString T10 = "Should the hugged actor be let go if they can't be shrunk any further.\nApplies only to Followers/Player. Others will be always let go.";
        PSString T11 = HugsInfo.c_str();

        ImGuiEx::HelpText("为什么拥抱没有开始", T11);
        ImGuiEx::CheckBox("启用动作", &Config::AI.Hugs.bEnableAction, T0);
        
        ImGui::BeginDisabled(!Config::AI.Hugs.bEnableAction);
        {
            ImGuiEx::SliderF("开始概率", &Config::AI.Hugs.fProbability, 1.0f, 100.0f, T1, "%.0f%%");

            ImGui::Spacing();

            ImGuiEx::CheckBox("允许碾压（随从与玩家）", &Config::AI.Hugs.bKillFollowersOrPlayer, T2);
            ImGuiEx::CheckBox("允许碾压（友好 NPC）", &Config::AI.Hugs.bKillFriendlies, T3);
            ImGuiEx::CheckBox("体型过小时停止（随从与玩家）", &Config::AI.Hugs.bStopIfCantShrink, T10);

            ImGui::Spacing();

            ImGuiEx::SliderF("动作间隔", &Config::AI.Hugs.fInterval, 1.0f, 10.0f, T5, "Every %.1f Second(s)");
            ImGuiEx::SliderF("治疗几率", &Config::AI.Hugs.fHealProb, 0.0f, 100.0f, T6, "%.0f%%");
            ImGuiEx::SliderF("碾压概率", &Config::AI.Hugs.fKillProb, 0.0f, 100.0f, T7, "%.0f%%");
            ImGuiEx::SliderF("缩小概率", &Config::AI.Hugs.fShrinkProb, 0.0f, 100.0f, T8, "%.0f%%");
            ImGuiEx::SliderF("缩小友方单位的几率", &Config::AI.Hugs.fFriendlyShrinkProb, 0.0f, 100.0f, T9, "%.0f%%");
        }
        ImGui::EndDisabled();

    }

    void DrawAIAction_ButtCrush() {

        PSString T0 = "启用臀部碾压动作。";
        PSString T1 = "设置开始臀部碾压动作的概率。";

        PSString T2 = "If the AI decides to start a butt crush action, choose between a fast one or a targeted one.\n"
		                              "Modify the chances here:\n"
		                              "0%% -> Always perform a fast one.\n"
		                              "100%% -> 始终执行定向动作。";

        PSString T3 = "设置进行定向臀部碾压时，尝试执行任意臀部碾压动作的间隔。";
        PSString T4 = "增大/减小成长的概率。建议将此数值保持在较高水平。";
        PSString T5 = "Increase/decrease the chance to perform the butt crush.\n"
		                              "Note: The chance to perform the crush is internally increased based on growth.\n"
		                              "若希望随从经常成长、过一段时间后才碾压，请将此值保持在较低水平。";

        ImGuiEx::CheckBox("启用动作", &Config::AI.ButtCrush.bEnableAction, T0);

        
        ImGui::BeginDisabled(!Config::AI.ButtCrush.bEnableAction);
        {
            ImGuiEx::SliderF("开始概率", &Config::AI.ButtCrush.fProbability, 1.0f, 100.0f, T1, "%.0f%%");
            ImGuiEx::SliderF("快速/瞄准碾压概率", &Config::AI.ButtCrush.fButtCrushTypeProb, 0.0f, 100.0f, T2, "%.0f%%");

            ImGui::Spacing();

            ImGuiEx::SliderF("目标动作间隔", &Config::AI.ButtCrush.fInterval, 1.0f, 10.0f, T3, "Every %.1f Second(s)");
            ImGuiEx::SliderF("增长概率", &Config::AI.ButtCrush.fGrowProb, 0.0f, 100.0f, T4, "%.0f%%");
            ImGuiEx::SliderF("碾压概率", &Config::AI.ButtCrush.fCrushProb, 0.0f, 100.0f, T5, "%.0f%%");
        }
        ImGui::EndDisabled();
    }

    void DrawAIAction_Grab() {

        PSString T0 = "启用抓取动作。";
        PSString T1 = "设置角色在条件允许时抓取他人的概率。";
        PSString T2 = "设置角色抓着某人时，尝试执行抓取动作的间隔。";
        PSString T3 = "设置角色决定投掷被抓取 NPC 的概率。";
        PSString T4 = "设置角色丸吞被抓 NPC 的概率。";
        PSString T5 = "设置角色碾压所抓 NPC 的几率。";
        PSString T6 = "设置角色将被抓取的 NPC 放入双峰之间的概率。";

        PSString T7 = "若 NPC 位于角色双峰之间，设置开始吸收动作的几率。";
        PSString T8 = "如果 NPC 位于角色的乳沟之间，设置发起丸吞动作的几率。";
        PSString T9 = "若 NPC 位于角色的双峰之间，设置开始碾压攻击动作的概率。";
        PSString T10 = "若 NPC 位于角色的双峰之间，设置开始窒息动作的概率。";

        PSString T11 = "设置角色被抓住时挣脱的概率。";
        PSString T12 = "设置双峰动作停止的概率。";

		PSString T13 = "设置角色开始抓取互动动作的概率。";
		PSString T14 = "设置角色在抓取互动中进行重度碾压的几率。";
		PSString T15 = "设置角色在抓取互动中进行丸吞的概率。";
		PSString T16 = "设置角色在抓取互动中亲吻的概率。";
		PSString T17 = "设置抓取互动亲吻时角色丸吞的概率。";
		PSString T18 = "设置抓取互动时戳弄的概率。";
		PSString T19 = "设置角色在抓取互动中弹指的几率。";
		PSString T20 = "设置角色在抓取互动中夹击的概率。";
		PSString T21 = "设置角色在抓取互动中开始研磨的概率。";
		PSString T22 = "设置角色在抓取互动中停止研磨的几率。";
		PSString T23 = "设置角色退出抓取互动的概率。";


        ImGuiEx::CheckBox("启用动作", &Config::AI.Grab.bEnableAction, T0);

        ImGui::BeginDisabled(!Config::AI.Grab.bEnableAction);
        {
            ImGuiEx::SliderF("开始概率", &Config::AI.Grab.fProbability, 1.0f, 100.0f, T1, "%.0f%%");
            ImGuiEx::SliderF("动作间隔", &Config::AI.Grab.fInterval, 1.0f, 10.0f, T2, "Every %.1f Second(s)");

            ImGui::Spacing();
            ImGui::Text("抓取动作");
            ImGuiEx::SliderF("投掷概率", &Config::AI.Grab.fThrowProb, 0.0f, 100.0f, T3, "%.0f%%");
            ImGuiEx::SliderF("丸吞概率", &Config::AI.Grab.fVoreProb, 0.0f, 100.0f, T4, "%.0f%%");
            ImGuiEx::SliderF("碾压概率", &Config::AI.Grab.fCrushProb, 0.0f, 100.0f, T5, "%.0f%%");
            ImGuiEx::SliderF("释放概率", &Config::AI.Grab.fReleaseProb, 0.0f, 100.0f, T11, "%.0f%%");


            ImGui::Spacing();

            ImGui::Text("乳沟动作");
            ImGuiEx::SliderF("放入双峰几率", &Config::AI.Grab.fCleavageProb, 0.0f, 100.0f, T6, "%.0f%%");
            ImGui::Spacing();
            ImGuiEx::SliderF("双峰吸收概率", &Config::AI.Grab.fCleavageAbsorbProb, 0.0f, 100.0f, T7, "%.0f%%");
            ImGuiEx::SliderF("双峰丸吞概率", &Config::AI.Grab.fCleavageVoreProb, 0.0f, 100.0f, T8, "%.0f%%");
            ImGuiEx::SliderF("双峰碾压概率", &Config::AI.Grab.fCleavageAttackProb, 0.0f, 100.0f, T9, "%.0f%%");
            ImGuiEx::SliderF("双峰窒息概率", &Config::AI.Grab.fCleavageSuffocateProb, 0.0f, 100.0f, T10, "%.0f%%");
            ImGuiEx::SliderF("停止双峰夹击的概率", &Config::AI.Grab.fCleavageStopProb, 0.0f, 100.0f, T12, "%.0f%%");

            ImGui::Spacing();

            ImGui::Text("抓取互动动作");
            ImGuiEx::SliderF("抓取互动开始概率", &Config::AI.Grab.fGrabPlayStartProb, 0.0f, 100.0f, T13, "%.0f%%");
            ImGui::Spacing();
            ImGuiEx::SliderF("抓取互动重碾压几率", &Config::AI.Grab.fGrabPlayHeavyCrushProb, 0.0f, 100.0f, T14, "%.0f%%");
            ImGuiEx::SliderF("抓取互动丸吞几率", &Config::AI.Grab.fGrabPlayVoreProb, 0.0f, 100.0f, T15, "%.0f%%");
            ImGuiEx::SliderF("抓取互动亲吻概率", &Config::AI.Grab.fGrabPlayKissProb, 0.0f, 100.0f, T16, "%.0f%%");
            ImGuiEx::SliderF("抓取互动亲吻丸吞概率", &Config::AI.Grab.fGrabPlayKissVoreProb, 0.0f, 100.0f, T17, "%.0f%%");
            ImGuiEx::SliderF("抓取互动戳弄几率", &Config::AI.Grab.fGrabPlayPokeProb, 0.0f, 100.0f, T18, "%.0f%%");
            ImGuiEx::SliderF("抓取互动弹击几率", &Config::AI.Grab.fGrabPlayFlickProb, 0.0f, 100.0f, T19, "%.0f%%");
            ImGuiEx::SliderF("抓取互动三明治概率", &Config::AI.Grab.fGrabPlaySandwichProb, 0.0f, 100.0f, T20, "%.0f%%");

            ImGuiEx::SliderF("抓取互动研磨开始概率", &Config::AI.Grab.fGrabPlayGrindStartProb, 0.0f, 100.0f, T21, "%.0f%%");
            ImGuiEx::SliderF("抓取互动研磨停止概率", &Config::AI.Grab.fGrabPlayGrindStopProb, 0.0f, 100.0f, T22, "%.0f%%");

            ImGuiEx::SliderF("抓取互动退出概率", &Config::AI.Grab.fGrabPlayExitProb, 0.0f, 100.0f, T23, "%.0f%%");

        }
        ImGui::EndDisabled();
    }

    void DrawAIAction_Calamity() {
        PSString TCHelp = "Tiny Calamity is a shout effect that is normally player exclusive\n"
                          "- 本 mod 默认没有办法将此效果应用到 NPC 身上";
        PSString WCHelp = "Wrathful Calamity is a one-shot attack that is normally player exclusive\n"
                          "- It can be performed only against humanoid enemies that are on low health\n"
                          "- 且仅在微小灾厄激活时";
        PSString T0 = "允许开始愤怒灾厄动作。";
        PSString T1 = "设置开始愤怒灾厄动作的几率。";
        PSString TC = "When Tiny Calamity is active: \n"
                        "- If ON: NPC's shrink enemy first, and only then do size action\n"
                        "- if OFF: NPC's ignore shrinking part and do anims right away\n"
                        "建议：保持开启，同体型动画看起来非常糟糕。";
        
        ImGui::Text("微小灾厄");
        ImGuiEx::HelpText("什么是微小灾厄", TCHelp);
        ImGuiEx::CheckBox("微小灾厄：启用缩小动画", &Config::AI.bCalamityShrinksFirst, TC);
        ImGui::Spacing();
        ImGui::Text("Wrathful Calamity");
        ImGuiEx::HelpText("什么是愤怒灾厄", WCHelp);
        ImGuiEx::CheckBox("启用动作", &Config::AI.WrathfulCalamity.bEnableAction, T0);
        ImGuiEx::SliderF("开始概率", &Config::AI.WrathfulCalamity.fProbability, 1.0f, 100.0f, T1, "%.0f%%", !Config::AI.WrathfulCalamity.bEnableAction);
    }

} 

namespace GTS {

	CategoryAI::CategoryAI() {
		m_name = "AI";
	}

    void CategoryAI::DrawLeft() {

        ImUtil_Unique 
		{

            PSString T0 = "全局启用/禁用随从动作 AI。";

            PSString T1 = "Set the time interval followers should attempt to start a new GTS action.\n"
                          "This does not guarantee a follower will do something every x seconds.\n"
                          "It just changes the time interval an attempt is made to start something.\n"
                          "是否执行取决于右侧面板中各动作配置的几率。";

            PSString T2 = "允许 AI 将玩家选为目标。";
            PSString T3 = "允许 AI 以其他随从为目标。";
            PSString T4 = "仅当 NPC 对执行者怀有敌意时，才允许 AI 执行动作。";
            PSString T5 = "仅当随从处于战斗中时才允许动作 AI 启用。";

            PSString T6 = "Prevent Followers from using regular attacks based on their size, when they're large.\n"
                          "- The chance to not attack increases with size.\n"
                          "- 仅当敌人靠近随从时才有效";

            PSString T7 = "开启后，即使附近没有敌人，也始终阻止随从发动攻击";

            PSString THelp = "The GTS AI checks at a configurable time interval what GTS actions it can start.\n"
                             "Whether the AI takes an action depends on said actions' probability settings.\n"
                             "If its probability percentage is low, the action is less likely to be started.\n"
                             "When all action chances are low, the AI is more likely to simply \"do nothing\".\n"
                             "Some actions (like hugs or grabs) have their own actions (sub-actions) that work on the same idea but with their own settings\n"
                             "你可以在本设置页面的右侧面板中修改他们。";

            if (ImGui::CollapsingHeader("AI 设置",ImUtil::HeaderFlagsDefaultOpen)) {

                ImGuiEx::HelpText("这是如何运作的", THelp);
                ImGuiEx::CheckBox("启用 AI",&Config::AI.bEnableActionAI, T0);

                {
                    ImGui::BeginDisabled(!Config::AI.bEnableActionAI);

                    ImGuiEx::SliderF("尝试开始新动作",&Config::AI.fMasterTimer, 2.0f, 15.0f, T1 ,"Every %.1f Seconds");
                    ImGui::Spacing();

                    ImGuiEx::CheckBox("以玩家为目标", &Config::AI.bAllowPlayer, T2);
                    ImGui::SameLine();
                    ImGuiEx::CheckBox("以其他随从为目标", &Config::AI.bAllowFollowers, T3);
                    ImGui::SameLine();
                    ImGuiEx::CheckBox("仅以敌对目标为对象", &Config::AI.bHostileOnly, T4);

                    ImGuiEx::CheckBox("仅战斗中启用 AI",&Config::AI.bCombatOnly, T5);
                    ImGuiEx::CheckBox("体型过大时禁用普通攻击", &Config::AI.bDisableAttacks, T6);
                    ImGuiEx::CheckBox("体型较大时始终禁用普通攻击", &Config::AI.bAlwaysDisableAttacks, T7, !Config::AI.bDisableAttacks);

                    ImGui::EndDisabled();
                }

                ImGui::Spacing();
            }
        }

        ImUtil_Unique 
		{
            
            PSString T0 = "Toggle whether Followers should have movement speed further reduced past x1.25 size.\n"
                            "- This toggle makes Follower Sprinting less likely based on size, so Followers will try to menacingly walk instead of sprinting\n"
                            "- Alters SpeedMult Actor Value, can reduce it up to 15\n\n"
                            "- 此开关需要启用“动态动画速度”开关才能生效";
            PSString T2 = "Toggle whether Followers should have decreased rotation speed past x1.25 size.\n\n"
                            "- 此开关需要启用“动态动画速度”开关才能生效";
            PSString T3 = "Toggle whether Followers should record movement speed of their legs/hands\n"
                             "- If on - followers won't push others away if just standing still\n"
                             "- 由于每帧都要记录每个随从的数据，可能会降低 fps";
            PSString T4 = "切换其他 NPC 靠近 GTS 时是否会恐慌。";

            if (ImGui::CollapsingHeader("杂项设置",ImUtil::HeaderFlagsDefaultOpen)) {
                ImGuiEx::CheckBox("降低移动速度属性值（AV）", &Config::AI.bSlowMovementDown, T0);
                ImGuiEx::CheckBox("降低战斗旋转速度", &Config::AI.bSlowRotationDown, T2);
                ImGuiEx::CheckBox("记录节点移动速度数据", &Config::AI.bRecordBoneSpeedData, T3);
                ImGuiEx::CheckBox("角色恐慌", &Config::AI.bPanic, T4);
                ImGui::Spacing();
            }
		}

    }

    void CategoryAI::DrawRight() {

		static ImGuiEx::CollapsingTabHeader ActionHeader (
            "AI 动作设置",
			{
				"丸吞",
				"践踏",
                "踢击 / 横扫",
                "大腿三明治",
                "大腿碾压",
                "拥抱",
                "臀部碾压",
                "抓取",
                "微小灾厄",
			}
        );

        ActionHeader.SetDisabledState(!Config::AI.bEnableActionAI);

        if (ImGuiEx::BeginCollapsingTabHeader(ActionHeader)) {
            // Content based on active tab
            switch (ActionHeader.GetActiveTab()) {
                case 0: DrawAIAction_Vore();          break;
                case 1: DrawAIAction_Stomps();        break;
                case 2: DrawAIAction_KickSwipe();     break;
                case 3: DrawAIAction_ThighSandwich(); break;
                case 4: DrawAIAction_ThighCrush();    break;
                case 5: DrawAIAction_Hugs();          break;
                case 6: DrawAIAction_ButtCrush();     break;
                case 7: DrawAIAction_Grab();          break;
                case 8: DrawAIAction_Calamity();      break;
				default:                              break;
            }
        }
        ImGuiEx::EndCollapsingTabHeader(ActionHeader);
    }
}