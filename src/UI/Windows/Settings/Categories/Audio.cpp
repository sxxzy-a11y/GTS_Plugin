#include "UI/Windows/Settings/Categories/Audio.hpp"

#include "Config/Config.hpp"

#include "UI/Controls/CheckBox.hpp"
#include "UI/Controls/Slider.hpp"
#include "UI/Controls/Text.hpp"
#include "UI/Controls/ToolTip.hpp"
#include "UI/Core/ImUtil.hpp"

using namespace GTS;


namespace GTS {

	CategoryAudio::CategoryAudio() {
		m_name = "Audio";
	}

	void CategoryAudio::DrawLeft(){

	    ImUtil_Unique 
		{

	        PSString T0 = "当玩家体型达到或超过某个阈值时，启用脚步声。";
	        PSString T1 = "在缓慢成长等法术持续期间启用呻吟音效。";

			PSString T2 = "Enables size variance for moans/laughs similar to footsteps, but without blendings\n"
	    	              "If disabled, it will always use normal size sounds.\n"
						  "Else picks matching sound category based on current size range:\n"
						  "normal/x2/x4/x8/x12/x24/x48/x96\n\n"
						  "- If you have no custom Moan/Laugh sounds, it does nothing.\n"
						  "- Sounds location: Data\\Sound\\fx\\GTS\\Moans_Laughs. Folders are empty by default.\n"
						  "- Possible usage: put edited variants of sounds with reverb/echo/etc in matching size folders";

			PSString T3 = "若为真，只有玩家角色能够呻吟/发笑";

			PSString T4 = "Replaces the custom High Heel Size sounds past x2 size with different sound sets\n"
	    	              "When not wearing High Heels - plays old sounds.\n"
	    	              "Requires High Heels: 'Enable Height Adjustment' to be ON to work";

			PSString T5 = "If True:\n"
						  "- audio of footsteps will attempt to smoothly swap between each other"
			              "- It can result in footsteps being quieter than without blending\n"
						  "- Because of blending, it can even play 2 sounds at once\n"
						  "If False: \n"
						  "- 超过体型阈值后脚步声立即改变。";

			PSString T6 = "启用/禁用笑声音效";
			PSString T7 = "启用/禁用呻吟声";

			PSString THelp = "Note: Moan/Laugh sounds are included in the mod if you chose to install them.\n"
							 "You can also add sounds by adding your own .wav files in the following folder:\n"
	    					 "(Your Skyrim Folder)\\Data\\Sound\\fx\\GTS\\Moans_Laughs";
	        
	        if(ImGui::CollapsingHeader("音效",ImUtil::HeaderFlagsDefaultOpen)){
				ImGuiEx::HelpText("关于音效的说明", THelp);

				ImGuiEx::CheckBox("启用呻吟", &Config::Audio.bMoanEnable, T6);
				ImGui::SameLine();
				ImGuiEx::CheckBox("启用笑声", &Config::Audio.bLaughEnable, T7);
				ImGuiEx::CheckBox("脚步声",&Config::Audio.bFootstepSounds,T0);
				ImGuiEx::CheckBox("缓慢增长时呻吟",&Config::Audio.bSlowGrowMoans, T1, !Config::Audio.bMoanEnable);

				ImGui::Spacing();

				ImGui::Text("呻吟与笑声");

				ImGui::BeginDisabled(!Config::Audio.bMoanEnable && !Config::Audio.bLaughEnable);
		        {
			        ImGuiEx::CheckBox("体型差异", &Config::Audio.bMoanLaughSizeVariants, T2);
					ImGui::SameLine();
					ImGuiEx::CheckBox("仅限玩家", &Config::Audio.bMoanLaughPCExclusive, T3);
		        }
				ImGui::EndDisabled();

				ImGui::Spacing();

				ImGuiEx::CheckBox("备选高跟鞋体型音效", &Config::Audio.bUseOtherHighHeelSet, T4);
				ImGuiEx::CheckBox("在脚步声之间平滑过渡", &Config::Audio.bBlendBetweenFootsteps, T5);

	            ImGui::Spacing();
	        }
	    }

		if (Runtime::IsSexlabInstalled()) {

			ImUtil_Unique
			{

				PSString THelp = "Sexlab/SL P+ has been detected as installed.\n"
								 "Its voices can be used used as an alternative for moans/laughs.\n";
								 "The voice type can be changed in SL's MCM.\n\n"
							     "Note: Only The Player / Current Followers will be listed as to not clutter this menu.\n"
							     "If this menu is empty it means none of the currently loaded actors are elidgible for this feature.";

				ImGui::BeginDisabled(!Config::Audio.bMoanEnable);

				if (ImGui::CollapsingHeader("替代语音选项", ImUtil::HeaderFlagsDefaultOpen)) {
					ImGuiEx::HelpText("What is this", THelp);

					static const auto Player = PlayerCharacter::GetSingleton();
					const auto ActiveTeammates = FindTeammates();

					// Build actor list
					std::vector<RE::Actor*> Actors = { Player };
					Actors.reserve(8);
					for (const auto T : ActiveTeammates) Actors.push_back(T);

					static int SelectedIdx = 0;
					SelectedIdx = std::clamp(SelectedIdx, 0, static_cast<int>(Actors.size()) - 1);

					const char* PreviewName = Actors[SelectedIdx]->GetName();
					if (ImGui::BeginCombo("角色", PreviewName)) {
						for (int i = 0; i < static_cast<int>(Actors.size()); ++i) {
							bool Selected = (SelectedIdx == i);
							if (ImGui::Selectable(Actors[i]->GetName(), Selected)) {
								SelectedIdx = i;
							}
							if (Selected) {
								ImGui::SetItemDefaultFocus();
							}
						}
						ImGui::EndCombo();
					}

					if (auto ActorData = Persistent::GetActorData(Actors[SelectedIdx])) {
						ImGui::SameLine();
						ImGui::Checkbox("使用 SL 语音", &ActorData->bUseSLVoice);
					}

					ImGui::Spacing();
				}
				ImGui::EndDisabled();
			}
		}
	}

	void CategoryAudio::DrawRight() {

		ImUtil_Unique 
		{

			PSString TpLow = "超过 1.0x 体型时的最低音高倍率，数值越低，角色体型越大时音高越低。";
			PSString TsMax = "改变音调降至最低时的目标体型比例。";
			PSString TpHi = "体型低于 1.0x 时的最高音调倍率；数值越低，角色越小时音调越低。";
			PSString TsMin = "调整音调达到最高时的目标体型比例。";

			PSString T0 = "切换 NPC 语音的音调是否应根据体型改变。";
			PSString T2 = "启用/禁用 NPC 被缩小至虚无时发出的死亡音效/尖叫声。";
			PSString T3 = "启用/禁用 NPC 被双峰吸收时发出的死亡音效/惨叫。";
			PSString T4 = "启用/禁用 NPC 被愤怒灾厄杀死时发出的死亡声/惨叫。";
			PSString T5 = "启用/禁用 NPC 被拥抱碾碎杀死时发出的死亡音效/尖叫。";
			PSString T6 = "启用/禁用 NPC 被碾压时的死亡音效/惨叫";
			PSString T7 = "启用/禁用 NPC 被丸吞时发出死亡声/惨叫。";
			PSString T8 = "呻吟与笑声的衰减范围倍率。数值越大，能听到的距离越远";
			PSString T9 = "呻吟与笑声的音量倍率。";
			PSString T10 = "切换 GTS 呻吟/笑声的音调是否应根据体型进行调整。";
			PSString T11 = "切换血腥音效的音调是否应根据 1.0 以下的微小体型进行调整";
			
			if (ImGui::CollapsingHeader("语音",ImUtil::HeaderFlagsDefaultOpen)) {
				ImGuiEx::CheckBox("正常语音音高覆盖",&Config::Audio.bEnableVoicePitchOverrideN, T0);
				ImGuiEx::CheckBox("GTS 语音音调覆盖", &Config::Audio.bEnableVoicePitchOverrideG, T10);
				ImGuiEx::CheckBox("小人血腥音效音调覆盖", &Config::Audio.bEnableGorePitchOverride, T11);

				const bool Enable = !Config::Audio.bEnableVoicePitchOverrideN && !Config::Audio.bEnableVoicePitchOverrideG;

				ImGuiEx::SliderF("最低音调", &Config::Audio.fMinVoiceFreq, 0.65f, 1.0f, TpLow, "%.3fx", Enable);
				ImGuiEx::SliderF("最低音高对应的体型", &Config::Audio.fTargetPitchAtScaleMax, 1.5f, 50.0f, TsMax, "At %.1fx", Enable);
				ImGui::Spacing();
				ImGuiEx::SliderF("最高音调", &Config::Audio.fMaxVoiceFreq, 1.0f, 1.75f, TpHi, "%.3fx", Enable);
				ImGuiEx::SliderF("最高音高对应的体型", &Config::Audio.fTargetPitchAtScaleMin, 0.10f, 0.6f, TsMin, "At %.2fx", Enable);

				ImGui::Spacing();
				
				ImGui::Text("静音死亡音效");
				ImGuiEx::CheckBox("缩小至虚无", &Config::Audio.bMuteShrinkToNothingDeathScreams,T2);
				ImGui::SameLine();
				//Store x-Pos of 2nd element
				auto FirstPos = ImGui::GetCursorPosX();

				ImGuiEx::CheckBox("胸部吸收", &Config::Audio.bMuteBreastAbsorptionDeathScreams,T3);

				ImGuiEx::CheckBox("Wrathful Calamity", &Config::Audio.bMuteFingerSnapDeathScreams,T4);
				ImGui::SameLine(FirstPos);
				ImGuiEx::CheckBox("拥抱碾压", &Config::Audio.bMuteHugCrushDeathScreams,T5);

				ImGuiEx::CheckBox("碾压", &Config::Audio.bMuteCrushDeathScreams, T6);
				ImGui::SameLine(FirstPos);
				ImGuiEx::CheckBox("丸吞", &Config::Audio.bMuteVoreDeathScreams,T7);
				
				ImGui::Spacing();
				ImGuiEx::SliderF("呻吟/笑声衰减", &Config::Audio.fFallOffMultiplier, 0.02f, 6.0f, T8, "%.2fx");
				ImGuiEx::SliderF("呻吟/笑声量", &Config::Audio.fVoiceVolumeMultiplier, 0.02f, 1.0f, T9, "%.2fx");

				ImGui::Spacing();
			}
		}
	}
}