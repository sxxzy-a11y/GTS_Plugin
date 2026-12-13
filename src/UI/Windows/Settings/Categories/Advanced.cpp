#include "UI/Windows/Settings/Categories/Advanced.hpp"

#include "UI/Core/ImUtil.hpp"

#include "UI/Controls/Button.hpp"
#include "UI/Controls/CheckBox.hpp"
#include "UI/Controls/ComboBox.hpp"
#include "UI/Controls/Slider.hpp"

#include "Utils/Plugin/Logger.hpp"

namespace GTS {

	CategoryAdvanced::CategoryAdvanced() {
		m_name = "Advanced";
	}

    bool CategoryAdvanced::IsVisible() const {
        return Config::Hidden.IKnowWhatImDoing;
    }

    void CategoryAdvanced::SetVisible(const bool a_visible) {
        Config::Hidden.IKnowWhatImDoing = a_visible;
    }

    void CategoryAdvanced::DrawLeft() {

        ImUtil_Unique 
		{

            PSString T0 = "显示或隐藏此页面。";

            if (ImGui::CollapsingHeader("Advanced", ImUtil::HeaderFlagsDefaultOpen)) {
                ImGuiEx::CheckBox("启用/禁用此页面", &Config::Hidden.IKnowWhatImDoing, T0);

                ImGui::Spacing();
            }
        }

        ImUtil_Unique 
		{

            PSString T0 = "Set the log severity level. The higher it is the more info is dumped into GTSPlugin.log";

            if (ImGui::CollapsingHeader("日志记录", ImUtil::HeaderFlagsDefaultOpen)) {

                if (ImGuiEx::ComboEx<spdlog::level::level_enum>("日志等级", Config::Advanced.sLogLevel, T0, false, true)) {
	                logger::SetLevel(Config::Advanced.sLogLevel.c_str());
				}

				ImGui::Spacing();

			}
        }

        ImUtil_Unique 
		{

            PSString T0 = "启用/禁用对玩家耐力和法力的 DamageAV。";
            PSString T1 = "启用后，GTS 动作将会有冷却时间。";
            PSString T2 = "在界面中强制执行最小/最大值。";
            PSString T3 = "为微小灾厄增加 9999999 秒持续时间";

            if (ImGui::CollapsingHeader("作弊", ImUtil::HeaderFlagsDefaultOpen)) {
                ImGuiEx::CheckBox("启用属性值伤害", &Config::Advanced.bDamageAV, T0);
                ImGuiEx::CheckBox("启用体型动作冷却", &Config::Advanced.bCooldowns, T1);
                ImGuiEx::CheckBox("强制滑杆范围", &Config::Advanced.bEnforceUIClamps, T2);
                ImGuiEx::CheckBox("无尽灾厄持续时间", &Config::Advanced.bEndlessCalamity, T3);

				{   // GTS Skill Level Setter
                    std::string Name = "None";
                    Actor* target = nullptr;
                    if (static const auto pickdata = CrosshairPickData::GetSingleton()) {
                        if (const auto actorhandle = pickdata->targetActor) {
                            if (const auto actorref = actorhandle.get().get()) {
                                if (const auto actor = skyrim_cast<Actor*>(actorref)) {
                                    target = actor;
                                }
                            }
                        }
                    }

                    if (!target) {
                        target = PlayerCharacter::GetSingleton();
                    }

                    if (auto data = Persistent::GetActorData(target)) {
                        float& level = (target == PlayerCharacter::GetSingleton()) ? (Runtime::GetGlobal(Runtime::GLOB.GTSSkillLevel)->value) : data->fGTSSkillLevel;
                        ImGui::Text("当前目标: %s [%0.f]", target->GetName(), level);

                        static int TargetLevel = 50;
                        ImGui::InputInt("目标等级", &TargetLevel, 1, 10);
                        if (ImGuiEx::Button("设置 GTS 技能等级")) {
                            level = static_cast<float>(TargetLevel);
                        }
                    }
                }
                ImGui::Spacing();
            }
        }
    }

    void CategoryAdvanced::DrawRight() {

        ImUtil_Unique 
		{

	        PSString T1 = "将玩家视为 NPC，从而让玩家也会执行随机动画";
	        PSString T2 = "启用使用 AI 管理器的实验性吞噬支持，旨在部分替代 DV 自身的伪 AI";
	        PSString T3 = "设置开始 DV 动作的概率。";

	        if (ImGui::CollapsingHeader("实验性功能",ImUtil::HeaderFlagsDefaultOpen)) {
                ImGuiEx::CheckBox("玩家 AI", &Config::Advanced.bPlayerAI, T1);

                ImGuiEx::CheckBox("DevourmentAI", &Config::Advanced.bEnableExperimentalDevourmentAI, T2, !Runtime::IsDevourmentInstalled());
                ImGuiEx::SliderF("Devourment AI 概率", &Config::Advanced.fExperimentalDevourmentAIProb, 1.0f, 100.0f, T3,"%.0f%%", !Config::Advanced.bEnableExperimentalDevourmentAI, !Runtime::IsDevourmentInstalled());

	            ImGui::Spacing();
	        }
        }

        ImUtil_Unique
		{

            PSString T0 = "将 GetAnimationSlowdown 的结果乘以此值（作为主公式之后应用的固定倍率）。";
            PSString T1 = "调整“SoftCore”公式，该公式用于计算动画随体型增大而减速的程度。";
            PSString T2 = "当 IsGTSBusy() 为真时，是否应强制将动画速度设为 1 倍速？";
            PSString T3 = "定义动画速度公式的下限值。（默认 0.1f）";

            if (ImGui::CollapsingHeader("动画速度", ImUtil::HeaderFlagsDefaultOpen)) {

                ImGuiEx::CheckBox("巨女动作始终保持 1 倍速", &Config::Advanced.bGTSAnimsFullSpeed, T2);
                ImGuiEx::SliderF("玩家动画速度", &Config::Advanced.fAnimSpeedAdjMultPlayer, 0.1f, 3.0f, T0);
                ImGuiEx::SliderF("队友动画速度", &Config::Advanced.fAnimSpeedAdjMultTeammate, 0.1f, 3.0f, T0);
                ImGuiEx::SliderF("动画速度下限", &Config::Advanced.fAnimspeedLowestBoundAllowed, 0.01f, 1.0f, T3);

                const float PlayerSlowDown = GetAnimationSlowdown(PlayerCharacter::GetSingleton());

                ImGui::Spacing();

                ImGui::Text("玩家减速: %.2fx", PlayerSlowDown);

                ImGui::Spacing();

                //https://www.desmos.com/calculator/vyofjrqmrn
                ImGui::Text("动画公式");
                ImGuiEx::SliderF3("Param K, N, S", &Config::Advanced.fAnimSpeedSoftCore.at(0), 0.0f, 10.0f, T1, "%.3f");
                ImGuiEx::SliderF2("参数 O、A", &Config::Advanced.fAnimSpeedSoftCore.at(3), 0.0f, 10.0f, T1, "%.3f");
                if (ImGuiEx::Button("重置")) {
                    Config::Advanced.fAnimSpeedSoftCore = { 0.140f, 0.540f, 1.350f, 1.0f, 0.0f };
                }

                ImGui::Spacing();
            }
        }

        ImUtil_Unique 
		{

            PSString THelp = "Here you can erase the internal actor data of this mod.\n"
        					 "Make sure you do this in a cell like qasmoke. Only Unloaded actor data will deleted.\n"
        					 "执行此操作后，你必须保存、关闭并重启游戏，否则可能会严重损坏游戏内容。";

	        if (ImGui::CollapsingHeader("数据管理",ImUtil::HeaderFlagsDefaultOpen)) {

                if (ImGuiEx::Button("清除持久数据", "清除持久化存储中的全部数据", false, 1.0f)) {
                	TES::GetSingleton()->PurgeBufferedCells();
                    logger::critical("Purged cell buffers in preperation of persistent erase.");
                	Persistent::EraseUnloadedData();
                }

                ImGui::SameLine();

                if (ImGuiEx::Button("清除临时数据", "清除 Transient 中的所有数据", false, 1.0f)) {
                    TES::GetSingleton()->PurgeBufferedCells();
                    logger::critical("Purged cell buffers in preperation of transient erase.");
                    Transient::EraseUnloadedData();
                }

                ImGui::SameLine();

                ImGui::TextColored(ImUtil::Colors::Warning, "说明 (!)");
                ImGuiEx::Tooltip(THelp, true);

                ImGui::Spacing();

	        }
        }
    }
}
