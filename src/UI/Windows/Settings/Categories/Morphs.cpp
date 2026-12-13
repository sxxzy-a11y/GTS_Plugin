#include "UI/Windows/Settings/Categories/Morphs.hpp"
#include "API/Racemenu.hpp"
#include "Config/Config.hpp"

#include "UI/GTSMenu.hpp"
#include "UI/Controls/Button.hpp"
#include "UI/Controls/CheckBox.hpp"
#include "UI/Controls/CollapsingTabHeader.hpp"
#include "UI/Controls/Slider.hpp"
#include "UI/Controls/Text.hpp"

#include "UI/Core/ImUtil.hpp"
#include "UI/Windows/Settings/SettingsWindow.hpp"

namespace {

    PSString THelp = "- !Altering Morphs can be very FPS expensive!\n"
                     "Here you can configure morph targets that will be applied to actors when certain actions are performed.\n\n"
                     "Morphs are split up in to morph categories (like breasts, belly, etc).\n"
                     "Each category can have multiple racemenu/bodyslide morphs defined (Up to 16) that are combined together.\n"
                     "你可以在 Outfit Studio 中加载你所用的身形 MOD，查看变形名称列表。";
                     

	void DrawMorphList(GameplayMorphSettings_t& settings) {

		constexpr int32_t kMax = 16;
		constexpr int32_t kLast = kMax - 1;

		ImGuiEx::HelpText("What is this", THelp);

		auto mark_modified = [] {
			if (auto* win = dynamic_cast<GTS::SettingsWindow*>(GTS::GTSMenu::WindowManager->wSettings)) {
				win->m_MorphDataWasModified = true;
			}
		};

		if (ImGuiEx::SliderF(
			"倍率",
			&settings.fMultiplier,
			0.1f,
			5.0f,
			"将最终合并的变形形状乘以此数值。",
			"%.2fx")) {
			mark_modified();
		}

		ImGui::SeparatorText("变形列表");

		static int32_t activeEditIndex = -1;

		auto shift_left_from = [&](int32_t idx) {
			for (int32_t j = idx; j < kLast; ++j) {
				settings.MorphNames[j] = std::move(settings.MorphNames[j + 1]);
				settings.MorphScales[j] = settings.MorphScales[j + 1];
			}
			settings.MorphNames[kLast].clear();
			settings.MorphScales[kLast] = 0.0f;
		};

		auto last_used_index = [&]() -> int32_t {
			for (int32_t i = kLast; i >= 0; --i) {
				if (!settings.MorphNames[i].empty()) {
					return i;
				}
			}
			return -1;
		};

		// Always show one empty row after the last non-empty entry (if capacity allows).
		const int32_t lastUsed = last_used_index();
		const int32_t renderUpTo = std::min(lastUsed + 1, kLast);

		const float itemWidth = ImGui::GetWindowWidth() * GTS::Config::UI.fItemWidth * 0.5f;

		for (int32_t i = 0; i <= renderUpTo; ++i) {
			ImGui::PushID(i);

			bool changed = false;

			ImGui::PushItemWidth(itemWidth);

			const bool nameChanged = ImGui::InputText(
				"##name",
				&settings.MorphNames[i],
				ImGuiInputTextFlags_AutoSelectAll
			);

			const bool isActive = ImGui::IsItemActive();

			if (isActive) {
				activeEditIndex = i;
			}
			else if (activeEditIndex == i) {
				// Field just lost focus: if it is empty and not the last slot, remove it by shifting.
				if (settings.MorphNames[i].empty() && i < kLast) {
					shift_left_from(i);
					changed = true;
				}
				activeEditIndex = -1;
			}

			ImGui::SameLine();

			const bool scaleChanged = ImGui::InputFloat(
				"##Scale",
				&settings.MorphScales[i],
				0.01f,
				0.1f,
				"%.2fx",
				ImGuiInputTextFlags_AutoSelectAll
			);

			ImGui::PopItemWidth();

			changed = changed || nameChanged || scaleChanged;

			// Delete button only for non-empty rows
			if (!settings.MorphNames[i].empty()) {
				ImGui::SameLine();
				if (ImGuiEx::ImageButton("##delete", ImageList::Export_Delete, 18, "删除此变形条目")) {
					shift_left_from(i);
					changed = true;

					// If we deleted the row being edited, clear edit tracking.
					if (activeEditIndex == i) {
						activeEditIndex = -1;
					}
				}
			}

			if (changed) {
				mark_modified();
			}

			ImGui::PopID();
		}
	}

}

namespace GTS {

    CategoryMorphs::CategoryMorphs() {
        m_name = "变形";
    }

    void CategoryMorphs::DrawLeft() {

        // ------- Morph Settings

        ImUtil_Unique
        {

			static ImGuiEx::CollapsingTabHeader MorphSettings(
	            "变形设置",
	            std::initializer_list<std::string>
	            {
	                "Breasts",
	            	"腹部"
	            }
            );

            if (!Racemenu::Loaded()) {
                MorphSettings.SetDisabledState(true);
                MorphSettings.SetExtraInfo("无法获取 Racemenu API");
            }

            if (ImGuiEx::BeginCollapsingTabHeader(MorphSettings)) {
                // Content based on active tab
                switch (MorphSettings.GetActiveTab()) {
                    case 0: {
                        ImGui::BeginDisabled(!Config::Gameplay.ActionSettings.bEnlargeBreastsOnAbsorption);
                        DrawMorphList(Config::Gameplay.ActionSettings.MorphListBreasts);
                        ImGui::EndDisabled();
                    } break;

					case 1: {
						ImGui::BeginDisabled(!Config::Gameplay.ActionSettings.bEnableBellyMorph);
						DrawMorphList(Config::Gameplay.ActionSettings.MorphListBelly);
						ImGui::EndDisabled();
					} break;

                    default: break;
                }

            }
        	ImGuiEx::EndCollapsingTabHeader(MorphSettings);
        }
    }

    void CategoryMorphs::DrawRight() {

        ImGui::BeginDisabled(!Racemenu::Loaded());

        ImUtil_Unique
        {
            if (ImGui::CollapsingHeader("性能", ImUtil::HeaderFlagsDefaultOpen)) {

                PSString T0 = "Minimum morph change threshold before applying updates.\n"
							  "Higher values reduce performance cost by skipping small changes, but may make transitions less smooth.\n"
							  "设为 0 可获得最大平滑度，但性能开销更高。";

                ImGuiEx::SliderF("更新间隔", &Config::Gameplay.ActionSettings.fMorphEPS, 0.0f, 0.3f, T0, "%.3fx");
                ImGui::Spacing();
            }
        }

        ImUtil_Unique
        {

            if (ImGui::CollapsingHeader("胸部变形设置", ImUtil::HeaderFlagsDefaultOpen)) {

                PSString T0 = "Enable breast growth after completing certain actions (like cleavage absorbtion).\n"
                                "- !修改变形可能会非常吃 FPS!";
                PSString T1 = "Toggle whether the morph should decrease over time.\n"
                                "- !修改变形可能会非常吃 FPS!";
				PSString T2 = "设置胸部随时间缩小的速率。";
				PSString T3 = "设置每次吸收后双峰应增大的量。";

                ImGuiEx::CheckBox("吸收时增大胸部", &Config::Gameplay.ActionSettings.bEnlargeBreastsOnAbsorption, T0);

				ImGui::BeginDisabled(!Config::Gameplay.ActionSettings.bEnlargeBreastsOnAbsorption);
                {
                    ImGuiEx::CheckBox("随时间缩小", &Config::Gameplay.ActionSettings.bShrinkBreastsOverTime, T1);
                    ImGuiEx::SliderF("缩小速率", &Config::Gameplay.ActionSettings.fBreastShrinkRate, 0.01f, 0.5f, T2, "%.2fx", !Config::Gameplay.ActionSettings.bShrinkBreastsOverTime);
                    ImGuiEx::SliderF("每次吸收的增长量", &Config::Gameplay.ActionSettings.fBreastsAbsorbIncrementBy, 0.1f, 5.0f, T3, "%.2fx");
                }
				ImGui::EndDisabled();

                ImGui::Spacing();
            }
        }

        ImUtil_Unique
        {

            if (ImGui::CollapsingHeader("腹部变形设置", ImUtil::HeaderFlagsDefaultOpen)) {

                PSString T0 = "Enable belly growth with vore actions.\n"
                            "- !修改变形可能会非常吃 FPS!";

				PSString T1 = "Toggle whether the morph should decrease over time.\n"
					"- !修改变形可能会非常吃 FPS!";

				PSString T2 = "The belly normally shrinks once eaten NPC's have been absored.\n"
				  "但你可以启用额外的渐进式缩小，其缩小速率可在此设置。";

            	PSString T3 = "设置每吞食一个 NPC 获得的成长量。";

                ImGuiEx::CheckBox("丸吞时腹部膨胀", &Config::Gameplay.ActionSettings.bEnableBellyMorph, T0);

				ImGui::BeginDisabled(!Config::Gameplay.ActionSettings.bEnableBellyMorph);
				{
					ImGuiEx::CheckBox("随时间缩小", &Config::Gameplay.ActionSettings.bShrinkBellyOverTime, T1);

					ImGuiEx::SliderF("缩小速率", &Config::Gameplay.ActionSettings.fBellyShrinkRate, 0.001f, 0.2f, T2, "%.3fx", !Config::Gameplay.ActionSettings.bShrinkBellyOverTime);
					ImGuiEx::SliderF("每次丸吞的增量", &Config::Gameplay.ActionSettings.fBellyAbsorbIncrementBy, 0.1f, 1.0f, T3, "%.2fx");
				}
				ImGui::EndDisabled();

                ImGui::Spacing();
            }
        }

		ImGui::EndDisabled();
    }
}