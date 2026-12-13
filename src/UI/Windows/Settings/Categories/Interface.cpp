#include "UI/Windows/Settings/Categories/Interface.hpp"

#include "Config/Config.hpp"

#include "UI/Windows/Settings/SettingsWindow.hpp"

#include "UI/Controls/CheckBox.hpp"
#include "UI/Controls/ComboBox.hpp"
#include "UI/Controls/Slider.hpp"

#include "UI/Core/ImStyleManager.hpp"
#include "UI/Core/ImWindowManager.hpp"
#include "UI/Core/ImUtil.hpp"

#include "UI/GTSMenu.hpp"


namespace GTS {

	CategoryInterface::CategoryInterface() {
		m_name = "Interface";
	}

	void CategoryInterface::DrawLeft(){

		const auto Window = dynamic_cast<SettingsWindow*>(GTSMenu::WindowManager->wSettings);
		if (!Window) return;
	
		WindowSettingsBase_t* Settings = &Window->GetBaseSettings();
		if (!Settings) return;

		//------------  Config Window

		ImUtil_Unique
		{

			PSString T0 = "Automatically handle positioning for this window.\n"
						  "Disabling this allows you to move and resize the settings window manually.\n"
						  "Otherwise, if left enabled you can adjust the position and window scale below.";

			PSString T1 = "按屏幕占比调整窗口大小。";
			PSString T2 = "选择窗口在屏幕上的对齐位置。";
			PSString T3 = "Adjust the offset relative to the selected anchor point.\n"
						  "左/右 | 上/下";

			PSString T5 = "调整状态窗口的不透明度。";
			PSString T6 = "调整状态窗口背景的不透明度。";

			if (ImGui::CollapsingHeader("配置窗口", ImUtil::HeaderFlagsDefaultOpen)) {

				ImGuiEx::CheckBox("锁定配置窗口位置", &Settings->bLock, T0);
				ImGui::BeginDisabled(!Settings->bLock);

				{
					ImGuiEx::SliderF("窗口大小", &Settings->fWindowSizePercent, 60.0f, 100.0f, T1,"%.0f%%");
					ImGuiEx::ComboEx<ImWindow::WindowAnchor>("Anchor", Settings->sAnchor, T2);
					ImGui::BeginDisabled(Settings->sAnchor == "kCenter");

					ImGuiEx::SliderF2("锚点偏移量", &Settings->f2Position.at(0), 0.0f, 1280.f, T3, "%.1f");


					ImGui::EndDisabled();
				}

				ImGui::EndDisabled();

				ImGui::Spacing();

				ImGuiEx::SliderF("窗口透明度", &Settings->fAlpha, 0.2f, 1.0f, T5, "%.2fx");
				ImGuiEx::SliderF("背景不透明度", &Settings->fBGAlphaMult, 0.2f, 1.0f, T6, "%.2fx");

				ImGui::Spacing();
			}
		}
	}

	void CategoryInterface::DrawRight(){

		// -----  Misc Settings

	    ImUtil_Unique
		{

	        PSString T0 = "选择要显示的计量单位类型。";

	        if(ImGui::CollapsingHeader("杂项设置",ImUtil::HeaderFlagsDefaultOpen)){
				ImGuiEx::ComboEx<LDisplayUnit_t>("测量单位",Config::UI.sDisplayUnits, T0);
	            ImGui::Spacing();
	        }
	    }


		// -----  UI Settings

	    ImUtil_Unique
		{

	        if(ImGui::CollapsingHeader("UI 设置",ImUtil::HeaderFlagsDefaultOpen)){

	            PSString T0 = "调整所有元素与字体的缩放比例。";
	            PSString T1 = "调整界面控件的宽度";
	            PSString T2 = "设置 UI 强调色。";
				PSString T3 = "Toggle whether to fully pause the game when a blocking menu (Like Settings) is open.\n"
							  "It's heavily recomended that you don't disable this.\n"
	        	              "Applies after closing and re-opening the menu.";

				PSString T4 = "Enable skyrim's backround blur effect if a blocking menu (Like Settings) is open.\n"
							  "Applies after closing and re-opening the menu.";

				PSString T5 = "Multiply game speed by this value when the settings menu is open.\n"
				              "Only works if \"Pause game\" is disabled.";

				ImGuiEx::SliderF("UI 缩放", &Config::UI.fScale, 0.5f, 2.0f, T0,"%.1fx");
	            if (ImGui::IsItemDeactivatedAfterEdit()) {
					ImStyleManager::ApplyStyle();
	            }

				ImGuiEx::SliderF("条目宽度", &Config::UI.fItemWidth, 0.4f, 0.7f, T1,"%.2fx");

	            ImGui::ColorEdit3("强调色", Config::UI.f3AccentColor.data(), ImGuiColorEditFlags_DisplayHSV);
	            if (ImGui::IsItemDeactivatedAfterEdit() || (ImGui::IsItemActive() && ImGui::GetIO().MouseDown[0])) {
					ImStyleManager::ApplyStyle();
	            }
	            if (ImGui::IsItemHovered()){
	                ImGui::SetTooltip(T2);
	            }

				ImGui::Spacing();

				ImGuiEx::CheckBox("暂停游戏", &Config::UI.bDoPause, T3);
				ImGui::SameLine();
				ImGuiEx::CheckBox("背景模糊", &Config::UI.bDoBGBlur, T4);
				ImGuiEx::SliderF("游戏时间倍率", &Config::UI.fSGTMMult, 0.05f, 1.0f, T5, "%.2fx", Config::UI.bDoPause);

	        }
	    }

		ImUtil_Unique
		{
			PSString T0 = "启用/禁用主菜单显示的信息窗口。";

			if (ImGui::CollapsingHeader("杂项" ,ImUtil::HeaderFlagsDefaultOpen)) {
				ImGuiEx::CheckBox("显示启动窗口", &Config::Persistent.bShowSplashScreen, T0);
			}
		}
	}
}
