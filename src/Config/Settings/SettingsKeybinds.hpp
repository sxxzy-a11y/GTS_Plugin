#pragma once
#include "Config/Util/TomlRefl.hpp"

//-------------------------------------------------------------------------------------------------------------------
//  ENUMS ----- Assumed to be the reference values 
//  magic_enum will use to convert an enum to a string representation for serialization (Saving The TOML)
//-------------------------------------------------------------------------------------------------------------------

//Don't forget to add the entries to CategoryNames as well if adding any new ones.
enum class LInputCategory_t : uint8_t {
	kDefault = 0,
	kMenu,
	kVore,
	kHugs,
	kThighs,
	kGrab,
	kBreats,
	kGrabPlay,
	kStomp,
	kKickSwipe,
	kMovement,
	kCrush,
	kCleavage,
	kCamera,
	kAbility,
	kMisc,

	kTotal
};



enum class LTriggerType_t : uint8_t {
	Once,
	Continuous,
	Release,
};

enum class LBlockInputTypes_t : uint8_t {
	Automatic,
	Always,
	Never,
};

//-------------------------------------------------------------------------------------------------------------------
//  BaseEventData_t Struct ----- Defines the type of data each toml table array entry will contain
//-------------------------------------------------------------------------------------------------------------------

struct BaseEventData_t {
	std::string Event;                      //Event Name
	std::vector<std::string> Keys;          //List Of Dinput key names Minus "DIK_ preffix"
	bool Exclusive = false;                 //Exclusive Flag
	std::string Trigger = "Once";           //Trigger Type
	float Duration = 0.0;                   //Trigger Duration
	std::string BlockInput = "Automatic";   //Block Game Input
	bool Disabled = false;                  //Completely Ignore Event
};
TOML_SERIALIZABLE(BaseEventData_t);

//-------------------------------------------------------------------------------------------------------------------
//  InputEvent_t Struct ----- Wrapper around the base input event.
//  Can hold static data that does not need to be serialized/saved.
//-------------------------------------------------------------------------------------------------------------------

struct InputEvent_t {

	const LInputCategory_t UICategory;
	const bool AdvFeature; //Disables/Hides Keybind if Advanced Settings is Disabled
	const char* const UIName = nullptr;
	const char* const UIDescription = nullptr;

	BaseEventData_t Event;
};

namespace Strings::Keybinds {
	constexpr PSString CategoryNames[] = {
		"默认",
		"菜单 / 界面",
		"丸吞",
		"拥抱",
		"大腿",
		"抓取",
		"（抓取）胸部",
		"(抓取) 互动",
		"践踏",
		"踢击 / 横扫",
		"移动",
		"碾压",
		"（抓取）乳沟",
		"镜头",
		"能力 / 技能",
		"其他"
	};

	static_assert(std::size(CategoryNames) == static_cast<size_t>(LInputCategory_t::kTotal));

}

namespace GTS {

    //----------------------------------------
    // EVENT LIST ----
    //----------------------------------------

    static inline const std::vector<InputEvent_t> DefaultEvents = {
    	
        /* // ----- EXAMPLE
        {
           .UICategory    = LInputCategory_t::kDefault,
		   .AdvFeature    = false,
		   .UIName        = nullptr,
		   .UIDescription = nullptr,
	        {
	            .Event      = "Event",
	            .Keys       = {"A", "B"},
	            .Exclusive  = false,
	            .Duration   = 1.0f,
	            .Trigger    = "Once",
	            .BlockInput = "Automatic",
	            .Disabled   = false,
	        }
        },
        */

		/*Note
		 * If the UI fields are left empty "" or nullptr
		 * the event name is used instead and no description will be displayed on hover.
		 */



        //=======================================================
	    //================ M E N U
	    //=======================================================

	    {
	        .UICategory    = LInputCategory_t::kMenu,
		    .AdvFeature    = false,
		    .UIName        = "设置菜单",
		    .UIDescription = "打开此窗口，也可禁用此按键，改用控制台命令 \"gts menu\" 再次打开。",
            .Event = {
		        .Event      = "OpenModSettings",
		        .Keys       = {"F1"},
		        .Trigger    = "Once",
		        .BlockInput = "Always"
		    }
	    },
        {
	        .UICategory    = LInputCategory_t::kMenu,
		    .AdvFeature    = false,
		    .UIName        = "技能树",
		    .UIDescription = "若已安装 \"Custom Skills Framework\"，则打开技能树",
			.Event = {
		        .Event      = "OpenSkillTree",
		        .Keys       = {"F4"},
		        .Trigger    = "Once",
		        .BlockInput = "Always"
		    }
        },
		{
	        .UICategory    = LInputCategory_t::kMenu,
		    .AdvFeature    = true,
		    .UIName        = "调试菜单",
		    .UIDescription = "打开调试菜单。",
			.Event = {
				.Event      = "OpenDebugMenu",
				.Keys       = {"LCONTROL", "LSHIFT", "F12"},
				.Trigger    = "Once",
				.BlockInput = "Always"
			}
		},
        {
	        .UICategory    = LInputCategory_t::kMenu,
		    .AdvFeature    = false,
		    .UIName        = "快速状态",
		    .UIDescription = "显示玩家与当前随从的简要体型信息。",
			.Event = {
                .Event      = "ShowQuickStats",
                .Keys       = {"F3"},
                .BlockInput = "Never"
            }
        },
        {
	        .UICategory    = LInputCategory_t::kMenu,
		    .AdvFeature    = true,
		    .UIName        = "体型报告",
		    .UIDescription = "在控制台打印NPC/玩家调试信息。",
			.Event = {
                .Event      = "DebugReport",
                .Keys       = {"RCONTROL"},
                .Duration   = 1.33f,
                .BlockInput = "Never"
            }
        },

        //========================================================
	    //================ V O R E
	    //========================================================
		{
	        .UICategory    = LInputCategory_t::kVore,
		    .AdvFeature    = false,
		    .UIName        = "开始快速丸吞",
		    .UIDescription = "开始基础丸吞动作（仅限站立）。",
			.Event = {
		        .Event      = "FastVore",
		        .Keys       = {"LSHIFT", "V"},
				.Trigger    = "Release",
				.Duration   = 0.0f,
		    }
        },
		{
	        .UICategory    = LInputCategory_t::kVore,
		    .AdvFeature    = false,
		    .UIName        = "开始缓慢丸吞",
		    .UIDescription = "开始基础丸吞动作。",
			.Event = {
		        .Event      = "Vore",
		        .Keys       = {"LSHIFT", "V"},
		        .Trigger    = "Continuous",
				.Duration   = 0.33f,
		    }
        },
        {
	        .UICategory    = LInputCategory_t::kVore,
		    .AdvFeature    = false,
		    .UIName        = "开始丸吞（玩家）",
		    .UIDescription = "以玩家为目标，开始基础丸吞动作。",
			.Event = {
		        .Event      = "PlayerVore",
		        .Keys       = {"LSHIFT", "V"},
		        .Trigger    = "Continuous",
		        .Duration   = 1.0f,
		        .BlockInput = "Never"
		    }
        },

        //========================================================
	    //================ S T O M P S
	    //========================================================

		{
	        .UICategory    = LInputCategory_t::kStomp,
		    .AdvFeature    = false,
		    .UIName        = "开始轻踩踏",
		    .UIDescription = "开始轻踩踏动作。",
			.Event = {
		        .Event      = "Stomp",
		        .Keys       = {"LSHIFT", "E"},
		        .Trigger    = "Release",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kStomp,
			.AdvFeature    = false,
			.UIName        = "开始重踩踏",
			.UIDescription = "开始重践踏动作。",
			.Event = {
		        .Event      = "Strong_Stomp",
		        .Keys       = {"LSHIFT", "E"},
		        .Trigger    = "Continuous",
		        .Duration   = 0.44f,
		    }
        },
		{
			.UICategory    = LInputCategory_t::kStomp,
			.AdvFeature    = false,
			.UIName        = "开始践踏",
			.UIDescription = "开始踩踏动作。",
			.Event = {
		        .Event      = "Trample",
		        .Keys       = {"LSHIFT", "E"},
		        .Trigger    = "Release",
		        .Duration   = 0.20f,
		    }
        },
    

        //========================================================
	    //================ T H I G H  C R U S H
	    //========================================================


        {
			.UICategory    = LInputCategory_t::kThighs,
			.AdvFeature    = false,
			.UIName        = "开始大腿碾压",
			.UIDescription = "开始大腿碾压动作。",
			.Event = {
		        .Event      = "ThighCrush",
		        .Keys       = {"LSHIFT", "W", "C"},
		        .Exclusive  = true
		    }
        },
        {
			.UICategory    = LInputCategory_t::kThighs,
			.AdvFeature    = false,
			.UIName        = "大腿碾压攻击",
			.UIDescription = "执行大腿碾压攻击/击杀动作。",
			.Event = {
		        .Event      = "ThighCrushKill",
		        .Keys       = {"LMB"},
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kThighs,
			.AdvFeature    = false,
			.UIName        = "退出大腿碾压",
			.UIDescription = "退出大腿碾压模式。",
			.Event = {
		        .Event      = "ThighCrushSpare",
		        .Keys       = {"W"},
		        .Exclusive  = true,
		        .BlockInput = "Never"
		    }
        },

		//========================================================
		//============ T H I G H  S A N D W I C H
		//========================================================

        {
			.UICategory    = LInputCategory_t::kThighs,
			.AdvFeature    = false,
			.UIName        = "开始大腿三明治",
			.UIDescription = "开始大腿三明治动作。",
			.Event = {
		        .Event      = "ThighSandwichEnter",
		        .Keys       = {"LSHIFT", "C"},
		        .Exclusive  = true,
		    }
        },
        {
			.UICategory    = LInputCategory_t::kThighs,
			.AdvFeature    = false,
			.UIName        = "开始大腿三明治（玩家）",
			.UIDescription = "以玩家为目标，开始大腿三明治动作。",
			.Event = {
		        .Event      = "PlayerThighSandwichEnter",
		        .Keys       = {"LSHIFT", "C"},
		        .Exclusive  = true,
		        .Trigger    = "Continuous",
		        .Duration   = 1.0f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kThighs,
			.AdvFeature    = false,
			.UIName        = "大腿三明治重击",
			.UIDescription = "在大腿三明治模式下执行重击。",
			.Event = {
		        .Event      = "ThighSandwichAttackHeavy",
		        .Keys       = {"LMB"},
		        .Trigger    = "Continuous",
		        .Duration   = 0.33f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kThighs,
			.AdvFeature    = false,
			.UIName        = "大腿三明治轻击",
			.UIDescription = "在大腿三明治模式下执行轻击。",
			.Event = {
		        .Event      = "ThighSandwichAttack",
		        .Keys       = {"LMB"},
		        .Trigger    = "Release",
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kThighs,
			.AdvFeature    = false,
			.UIName        = "退出大腿三明治",
			.UIDescription = "退出大腿三明治模式。",
			.Event = {
		        .Event      = "ThighSandwichExit",
		        .Keys       = {"W"},
		        .Exclusive  = true,
		        .BlockInput = "Never"
		    }
        },


		//========================================================
		//============ T H I G H  S A N D W I C H - P A R T  2
		//========================================================

		{
			.UICategory = LInputCategory_t::kThighs,
			.AdvFeature = false,
			.UIName = "开始大腿三明治臀部模式",
			.UIDescription = "进入大腿三明治臀部模式。",
			.Event = {
				.Event = "SandwichButtStart",
				.Keys = {"LSHIFT", "H"},
				.Exclusive = true,
			}
		},
		{
			.UICategory = LInputCategory_t::kThighs,
			.AdvFeature = false,
			.UIName = "停止大腿三明治臀部模式",
			.UIDescription = "退出大腿三明治臀部模式。",
			.Event = {
				.Event = "SandwichButtStop",
				.Keys = {"LSHIFT", "H"},
				.Exclusive = true,
			}
		},
		{
			.UICategory = LInputCategory_t::kThighs,
			.AdvFeature = false,
			.UIName = "大腿三明治臀部重击",
			.UIDescription = "在大腿三明治臀部模式下进行臀部重击。",
			.Event = {
				.Event = "SandwichHeavyAttack",
				.Keys       = {"LMB"},
		        .Exclusive  = true,
		        .Trigger    = "Continuous",
		        .Duration   = 0.33f,
		        .BlockInput = "Never"
			}
		},
		{
			.UICategory = LInputCategory_t::kThighs,
			.AdvFeature = false,
			.UIName = "大腿三明治臀部轻击",
			.UIDescription = "在大腿三明治臀部模式下进行臀部轻击。",
			.Event = {
				.Event = "SandwichLightAttack",
				.Keys = {"LMB"},
				.Exclusive = true,
				.Trigger = "Release"
			}
		},
		{
			.UICategory = LInputCategory_t::kThighs,
			.AdvFeature = false,
			.UIName = "大腿三明治成长",
			.UIDescription = "在大腿三明治臀部模式中增长体型。需要技能。",
			.Event = {
				.Event = "SandwichGrowth",
				.Keys = {"W"},
				.Exclusive = true
			}
		},
		{
			.UICategory = LInputCategory_t::kThighs,
			.AdvFeature = false,
			.UIName = "开始大腿三明治研磨",
			.UIDescription = "对被臀部夹住的 NPC 持续进行研磨动作。",
			.Event = {
				.Event = "SandwichGrindStart",
				.Keys = {"S"},
				.Exclusive = true,
			}
		},
		{
			.UICategory = LInputCategory_t::kThighs,
			.AdvFeature = false,
			.UIName = "停止大腿三明治研磨",
			.UIDescription = "停止研磨被臀部夹住的 NPC。",
			.Event = {
				.Event = "SandwichGrindStop",
				.Keys = {"S"},
				.Exclusive = true,
			}
		},

		{
			.UICategory = LInputCategory_t::kThighs,
			.AdvFeature = false,
			.UIName = "大腿三明治胎内回归/丸吞",
			.UIDescription = "丸吞被臀部夹住的 NPC。",
			.Event = {
				.Event = "SandwichUB",
				.Keys = {"V"},
				.Exclusive = true,
				.Duration = 0.33f,
			}
		},

        //========================================================
	    //============ K I C K S
	    //========================================================

        {
			.UICategory    = LInputCategory_t::kKickSwipe,
			.AdvFeature    = false,
			.UIName        = "开始轻踢",
			.UIDescription = "施展一次轻踢。",
			.Event = {
		        .Event      = "LightKick",
		        .Keys       = {"LALT", "E"},
		        .Trigger    = "Release",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kKickSwipe,
			.AdvFeature    = false,
			.UIName        = "开始重踢",
			.UIDescription = "施展一次重踢。",
			.Event = {
		        .Event      = "HeavyKick_High",
		        .Keys       = {"LALT", "E"},
		        .Trigger    = "Continuous",
		        .Duration   = 0.33f,
		    }
        },
        {
			.UICategory    = LInputCategory_t::kKickSwipe,
			.AdvFeature    = false,
			.UIName        = "开始重型低踢",
			.UIDescription = "施展重踢的另一种变体。",
			.Event = {
		        .Event      = "HeavyKick_Low",
		        .Keys       = {"LALT", "E"},
		        .Trigger    = "Release",
		        .Duration   = 0.1f,
		    }
        },

        //========================================================
	    //============ C R A W L I N G
	    //========================================================

        {
			.UICategory    = LInputCategory_t::kMovement,
			.AdvFeature    = false,
			.UIName        = "切换爬行（玩家）",
			.UIDescription = "在常规潜行动画与替代爬行动画之间切换。",
			.Event = {
		        .Event      = "TogglePlayerCrawl",
		        .Keys       = {"NUMPAD1"},
		    }
        },
        {
			.UICategory    = LInputCategory_t::kMovement,
			.AdvFeature    = false,
			.UIName        = "切换爬行（随从）",
			.UIDescription = "在常规潜行动画与替代爬行动画之间切换。",
			.Event = {
		        .Event      = "ToggleFollowerCrawl",
		        .Keys       = {"NUMPAD3"},
		    }
        },
        {
			.UICategory    = LInputCategory_t::kKickSwipe,
			.AdvFeature    = false,
			.UIName        = "开始轻横扫 ",
			.UIDescription = "执行轻挥击攻击（仅在潜行/爬行时有效）。",
			.Event = {
		        .Event      = "LightSwipe",
		        .Keys       = {"LALT", "E"},
		        .Trigger    = "Release",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kKickSwipe,
			.AdvFeature    = false,
			.UIName        = "开始重横扫",
			.UIDescription = "执行轻挥击攻击（仅在潜行/爬行时有效）。",
			.Event = {
		        .Event      = "HeavySwipe",
		        .Keys       = {"LALT", "E"},
		        .Trigger    = "Continuous",
		        .Duration   = 0.33f,
		    }
        },

        //========================================================
	    //============ C L E A V A G E
	    //========================================================

        {
			.UICategory    = LInputCategory_t::kCleavage,
			.AdvFeature    = false,
			.UIName        = "进入双峰模式",
			.UIDescription = "进入双峰模式（需要先将一名 NPC 放入其中）。",
			.Event = {
		        .Event      = "CleavageEnter",
		        .Keys       = {"LSHIFT", "H"},
		    }
        },
        {
			.UICategory    = LInputCategory_t::kCleavage,
			.AdvFeature    = false,
			.UIName        = "退出乳沟模式",
			.UIDescription = "退出双峰模式，回到胸部抱持模式。",
			.Event = {
		        .Event      = "CleavageExit",
		        .Keys       = {"RMB"},
		        .BlockInput = "Never"
		    }
        },
		{
			.UICategory    = LInputCategory_t::kCleavage,
			.AdvFeature    = false,
			.UIName        = "双峰轻攻击",
			.UIDescription = "进行轻击。",
			.Event = {
		        .Event      = "CleavageLightAttack",
		        .Keys       = {"LMB"},
		        .Exclusive  = true,
		        .Trigger    = "Release",
		        .BlockInput = "Never"
		    }
		},
        {
			.UICategory    = LInputCategory_t::kCleavage,
			.AdvFeature    = false,
			.UIName        = "双峰重击",
			.UIDescription = "进行重击。",
			.Event = {
		        .Event      = "CleavageHeavyAttack",
		        .Keys       = {"LMB"},
		        .Exclusive  = true,
		        .Trigger    = "Continuous",
		        .Duration   = 0.33f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kCleavage,
			.AdvFeature    = false,
			.UIName        = "双峰窒息",
			.UIDescription = "施展双峰窒息攻击/动作。",
			.Event = {
		        .Event      = "CleavageSuffocate",
		        .Keys       = {"W"},
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kCleavage,
			.AdvFeature    = false,
			.UIName        = "双峰吸收",
			.UIDescription = "吸收（并杀死）被抓住的 NPC。",
			.Event = {
		        .Event      = "CleavageAbsorb",
		        .Keys       = {"S"},
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kCleavage,
			.AdvFeature    = false,
			.UIName        = "双峰丸吞",
			.UIDescription = "丸吞/吃掉所抓的 NPC。",
			.Event = {
		        .Event      = "CleavageVore",
		        .Keys       = {"V"},
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kCleavage,
			.AdvFeature    = false,
			.UIName        = "乳沟绞杀",
			.UIDescription = "执行双峰勒紧攻击/动作。",
			.Event = {
		        .Event      = "CleavageDOT",
		        .Keys       = {"E"},
		    }
        },

        //========================================================
		//============ H U G S
		//========================================================

        {
			.UICategory    = LInputCategory_t::kHugs,
			.AdvFeature    = false,
			.UIName        = "开始拥抱",
			.UIDescription = "开始拥抱动作并进入拥抱模式。",
			.Event = {
		        .Event      = "HugAttempt",
		        .Keys       = {"LSHIFT", "H"},
		        .Trigger    = "Release",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kHugs,
			.AdvFeature    = false,
			.UIName        = "开始拥抱（玩家）",
			.UIDescription = "以玩家为目标，开始拥抱动作并进入拥抱模式。",
			.Event = {
		        .Event      = "HugPlayer",
		        .Keys       = {"LSHIFT", "H"},
		        .Trigger    = "Continuous",
		        .Duration   = 1.0f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kHugs,
			.AdvFeature    = false,
			.UIName        = "拥抱缩小",
			.UIDescription = "施展拥抱缩小攻击/动作。",
			.Event = {
		        .Event      = "HugShrink",
		        .Keys       = {"LMB"},
		        .Exclusive  = true,
		        .Trigger    = "Release"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kHugs,
			.AdvFeature    = false,
			.UIName        = "拥抱治疗",
			.UIDescription = "执行拥抱治疗动作。",
			.Event = {
		        .Event      = "HugHeal",
		        .Keys       = {"LMB"},
		        .Exclusive  = true,
		        .Trigger    = "Continuous",
		        .Duration   = 0.33f,
		    }
        },
        {
			.UICategory    = LInputCategory_t::kHugs,
			.AdvFeature    = false,
			.UIName        = "拥抱碾压",
			.UIDescription = "执行拥抱碾压动作（将杀死被抱住的目标）。",
			.Event = {
		        .Event      = "HugCrush",
		        .Keys       = {"S"},
		    }
        },
        {
			.UICategory    = LInputCategory_t::kHugs,
			.AdvFeature    = false,
			.UIName        = "退出拥抱 / 释放",
			.UIDescription = "释放抱住的 NPC / 目标并退出拥抱模式。",
			.Event = {
		        .Event      = "HugRelease",
		        .Keys       = {"RMB"},
		        .Exclusive  = true,
		        .BlockInput = "Never"
			}
        },

        //========================================================
	    //============ B U T T / B R E A S T   C R U S H
	    //========================================================

        {
			.UICategory    = LInputCategory_t::kCrush,
			.AdvFeature    = false,
			.UIName        = "开始快速碾压",
			.UIDescription = "开始无目标的臀部/胸部碾压动作。",
			.Event = {
		        .Event      = "QuickButtCrushStart",
		        .Keys       = {"LSHIFT", "B"},
		        .Trigger    = "Continuous",
		        .Duration   = 1.0f,
		    }
        },
        {
			.UICategory    = LInputCategory_t::kCrush,
			.AdvFeature    = false,
			.UIName        = "开始瞄准碾压",
			.UIDescription = "开始瞄准臀部/胸部碾压动作并进入碾压模式。",
			.Event = {
		        .Event      = "ButtCrushStart",
		        .Keys       = {"LSHIFT", "B"},
		        .Trigger    = "Release",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kCrush,
			.AdvFeature    = false,
			.UIName        = "开始瞄准碾压（玩家）",
			.UIDescription = "以玩家为目标，开始定向臀部/双峰碾压动作，并进入碾压模式。",
			.Event = {
		        .Event      = "ButtCrushStart_Player",
		        .Keys       = {"LSHIFT", "B"},
		        .Trigger    = "Continuous",
		        .Duration   = 1.0f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kCrush,
			.AdvFeature    = false,
			.UIName        = "碾压成长",
			.UIDescription = "在碾压模式中进行增长动作。",
			.Event = {
		        .Event      = "ButtCrushGrow",
		        .Keys       = {"W"},
		        .Trigger    = "Continuous",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kCrush,
			.AdvFeature    = false,
			.UIName        = "碾压攻击",
			.UIDescription = "执行碾压攻击，同时退出碾压模式。",
			.Event = {
		        .Event      = "ButtCrushAttack",
		        .Keys       = {"LMB"},
		        .Duration   = 0.0f,
		    }
        },

        //========================================================
        //======== P R O N E   B E H A V I O R
        //========================================================

        {
			.UICategory    = LInputCategory_t::kMovement,
			.AdvFeature    = false,
			.UIName        = "进入俯卧状态",
			.UIDescription = "进入匍匐模式（仅当已处于潜行/爬行状态时可用）。",
			.Event = {
		        .Event      = "SBO_ToggleProne",
		        .Keys       = {"X"},
		        .Trigger    = "Continuous",
		        .Duration   = 0.66f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kMovement,
			.AdvFeature    = false,
			.UIName        = "匍匐扑倒（站立状态）",
			.UIDescription = "在非潜行/爬行状态下扑倒到地面，进入俯卧模式。",
			.Event = {
		        .Event      = "SBO_ToggleDive_Standing",
		        .Keys       = {"W", "S"},
		        .Trigger    = "Continuous",
		        .Duration   = 0.50f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kMovement,
			.AdvFeature    = false,
			.UIName        = "俯卧扑倒（潜行）",
			.UIDescription = "在潜行/爬行时扑倒在地，进入匍匐模式。",
			.Event = {
		        .Event      = "SBO_ToggleDive_Sneak",
		        .Keys       = {"W", "S"},
		        .Trigger    = "Continuous",
		        .Duration   = 0.50f,
		        .BlockInput = "Never"
		    }
        },

        //========================================================
	    //========================= G R A B
	    //======================================================== 

        {
			.UICategory    = LInputCategory_t::kGrab,
			.AdvFeature    = false,
			.UIName        = "开始抓取",
			.UIDescription = "开始抓取动作并进入抓取模式。",
			.Event = {
		        .Event      = "GrabOther",
		        .Keys       = {"F"},
		        .Duration   = 0.25f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kGrab,
			.AdvFeature    = false,
			.UIName        = "开始抓取（玩家）",
			.UIDescription = "开始抓取动作，以玩家为目标进入抓取模式。",
			.Event = {
		        .Event      = "GrabPlayer",
		        .Keys       = {"F"},
		        .Trigger    = "Continuous",
		        .Duration   = 1.0f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kGrab,
			.AdvFeature    = false,
			.UIName        = "抓取攻击",
			.UIDescription = "对被抓角色执行抓取碾压攻击。",
			.Event = {
				.Event      = "GrabAttack",
		        .Keys       = {"E"},
		        .Trigger    = "Continuous",
		        .Duration   = 0.50f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kGrab,
			.AdvFeature    = false,
			.UIName        = "抓取丸吞",
			.UIDescription = "丸吞被抓住的角色。",
			.Event = {
		        .Event      = "GrabVore",
		        .Keys       = {"V"},
		        .Trigger    = "Continuous",
		        .Duration   = 0.50f,
		    }
        },
        {
			.UICategory    = LInputCategory_t::kGrab,
			.AdvFeature    = false,
			.UIName        = "抓取投掷",
			.UIDescription = "扔出被抓住的角色并退出抓取模式。",
			.Event = {
		        .Event      = "GrabThrow",
		        .Keys       = {"X"},
		        .Trigger    = "Continuous",
		        .BlockInput = "Never"
		    }
        },
        {
		    .UICategory    = LInputCategory_t::kGrab,
			.AdvFeature    = false,
			.UIName        = "退出抓取 / 释放",
			.UIDescription = "放下被抓住的角色并退出抓取模式。",
			.Event = {
		        .Event      = "GrabRelease",
		        .Keys       = {"RMB"},
		    }
        },

		//========================================================
		//========================= G R A B  B R E A S T S
		//======================================================== 


        {
			.UICategory    = LInputCategory_t::kBreats,
			.AdvFeature    = false,
			.UIName        = "放入胸部",
			.UIDescription = "Place the held character between the holder's breasts.\n(This leaves grab mode, so you can grab another NPC while having another between breasts)",
			.Event = {
		        .Event      = "BreastsPut",
		        .Keys       = {"LSHIFT", "B"},
		        .Duration   = 0.50f,
		    }
        },
        {
			.UICategory    = LInputCategory_t::kBreats,
			.AdvFeature    = false,
			.UIName        = "从双峰中取出",
			.UIDescription = "将放入的角色从持有者的双峰中取出。",
			.Event = {
		        .Event      = "BreastsRemove",
		        .Keys       = {"LSHIFT", "B"},
		        .Duration   = 0.50f,
		    }
        },


        //========================================================
	    //========================= G R A B  P L A Y
	    //======================================================== 

        {
			.UICategory    = LInputCategory_t::kGrabPlay,
			.AdvFeature    = false,
			.UIName        = "开始抓取互动",
			.UIDescription = "与被抓角色进入抓取互动模式。",
			.Event = {
		        .Event      = "GrabPlay_Start",
		        .Keys       = {"LSHIFT", "H"},
		        .Trigger    = "Once",
		        .Duration   = 0.0f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kGrabPlay,
			.AdvFeature    = false,
			.UIName        = "退出抓取互动",
			.UIDescription = "退出抓取互动模式。",
			.Event = {
		        .Event      = "GrabPlay_Exit",
		        .Keys       = {"LSHIFT","H"},
		        .Trigger    = "Once",
		        .Duration   = 0.0f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kGrabPlay,
			.AdvFeature    = false,
			.UIName        = "抓取互动碾压",
			.UIDescription = "执行碾压攻击。",
			.Event = {
		        .Event      = "GrabPlay_CrushHeavy",
		        .Keys       = {"LMB"},
		        .Trigger    = "Continuous",
		        .Duration   = 0.5f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kGrabPlay,
			.AdvFeature    = false,
			.UIName        = "抓取互动丸吞",
			.UIDescription = "丸吞被抓住的角色。",
			.Event = {
		        .Event      = "GrabPlay_Vore",
		        .Keys       = {"V"},
		        .Trigger    = "Once",
		        .Duration   = 0.0f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kGrabPlay,
			.AdvFeature    = false,
			.UIName        = "抓取互动亲吻",
			.UIDescription = "亲吻被抓取的角色，并治疗对方。",
			.Event = {
		        .Event      = "GrabPlay_Kiss",
		        .Keys       = {"E"},
		        .Trigger    = "Once",
		        .Duration   = 0.0f,
		        .BlockInput = "Never"
		    }
        },
		{
			.UICategory    = LInputCategory_t::kGrabPlay,
			.AdvFeature    = false,
			.UIName        = "抓取互动亲吻时丸吞",
			.UIDescription = "在执行亲吻动作的同时，丸吞被抓着的角色。",
			.Event = {
				.Event      = "GrabPlay_KissVore",
				.Keys       = {"V"},
				.Trigger    = "Once",
				.Duration   = 0.0f,
				.BlockInput = "Never"
			}
		},
        {
			.UICategory    = LInputCategory_t::kGrabPlay,
			.AdvFeature    = false,
			.UIName        = "抓取互动戳弄",
			.UIDescription = "戳弄被抓住的角色。",
			.Event = {
		        .Event      = "GrabPlay_Poke",
		        .Keys       = {"LMB"},
		        .Trigger    = "Once",
		        .Duration   = 0.0f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kGrabPlay,
			.AdvFeature    = false,
			.UIName        = "抓取互动弹指",
			.UIDescription = "将抓着的角色弹飞，并退出抓取模式。",
			.Event = {
		        .Event      = "GrabPlay_Flick",
		        .Keys       = {"RMB"},
		        .Trigger    = "Once",
		        .Duration   = 0.0f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kGrabPlay,
			.AdvFeature    = false,
			.UIName        = "抓取互动大腿三明治",
			.UIDescription = "执行大腿三明治夹击动作。",
			.Event = {
		        .Event      = "GrabPlay_Sandwich",
		        .Keys       = {"S"},
		        .Trigger    = "Once",
		        .Duration   = 0.0f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kGrabPlay,
			.AdvFeature    = false,
			.UIName        = "抓取互动研磨（进入）",
			.UIDescription = "进入抓取互动研磨模式，这会缓慢伤害被抓住的角色。",
			.Event = {
		        .Event      = "GrabPlay_GrindStart",
		        .Keys       = {"W"},
		        .Trigger    = "Once",
		        .Duration   = 0.0f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kGrabPlay,
			.AdvFeature    = false,
			.UIName        = "抓取互动研磨（退出）",
			.UIDescription = "退出抓取互动研磨模式。",
			.Event = {
		        .Event      = "GrabPlay_GrindStop",
		        .Keys       = {"W"},
		        .Trigger    = "Once",
		        .Duration   = 0.0f,
		        .BlockInput = "Never"
		    }
        },

        //========================================================
	    //========================= C A M E R A
	    //========================================================

        {
			.UICategory    = LInputCategory_t::kCamera,
			.AdvFeature    = false,
			.UIName        = "镜头重置（水平）",
			.UIDescription = "重置临时水平镜头偏移量。",
			.Event = {
		        .Event      = "HorizontalCameraReset",
		        .Keys       = {"RIGHT", "LEFT"},
		        .Trigger    = "Continuous",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kCamera,
			.AdvFeature    = false,
			.UIName        = "镜头重置(垂直)",
			.UIDescription = "重置临时的垂直镜头偏移。",
			.Event = {
		        .Event      = "VerticalCameraReset",
		        .Keys       = {"UP", "DOWN"},
		        .Trigger    = "Continuous",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kCamera,
			.AdvFeature    = false,
			.UIName        = "平移镜头（右）",
			.UIDescription = "暂时将镜头向右平移。",
			.Event = {
		        .Event      = "CameraRight",
		        .Keys       = {"LALT", "RIGHT"},
		        .Trigger    = "Continuous",
		    }
        },
		{
			.UICategory    = LInputCategory_t::kCamera,
			.AdvFeature    = false,
			.UIName        = "镜头平移（左）",
			.UIDescription = "暂时将镜头左移。",
			.Event = {
				.Event      = "CameraLeft",
				.Keys       = {"LALT", "LEFT"},
				.Trigger    = "Continuous",
			}
		},
        {
			.UICategory    = LInputCategory_t::kCamera,
			.AdvFeature    = false,
			.UIName        = "镜头平移（上）",
			.UIDescription = "暂时将镜头上移。",
			.Event = {
		        .Event      = "CameraUp",
		        .Keys       = {"LALT", "UP"},
		        .Trigger    = "Continuous",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kCamera,
			.AdvFeature    = false,
			.UIName        = "镜头平移（向下）",
			.UIDescription = "临时将镜头向下平移。",
			.Event = {
		        .Event      = "CameraDown",
		        .Keys       = {"LALT", "DOWN"},
		        .Trigger    = "Continuous",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kCamera,
			.AdvFeature    = false,
			.UIName        = "切换镜头模式",
			.UIDescription = "在不同的镜头模式之间切换。",
			.Event = {
		        .Event      = "SwitchCameraMode",
		        .Keys       = {"F2"}
		    }
        },

        //========================================================
		//========================= A N I M  S P E E D
		//========================================================

        {
			.UICategory    = LInputCategory_t::kMisc,
			.AdvFeature    = false,
			.UIName        = "攻击加速",
			.UIDescription = "提高部分动画的攻击速度。",
			.Event = {
		        .Event      = "AnimSpeedUp",
		        .Keys       = {"LMB"},
		        .Trigger    = "Continuous",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kMisc,
			.AdvFeature    = false,
			.UIName        = "攻击减速",
			.UIDescription = "降低部分动画的攻击速度。",
			.Event = {
		        .Event      = "AnimSpeedDown",
		        .Keys       = {"RMB"},
		        .Trigger    = "Continuous",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kMisc,
			.AdvFeature    = false,
			.UIName        = "攻击最大速度",
			.UIDescription = "将支持的动作的攻击速度设为最大。",
			.Event = {
		        .Event      = "AnimMaxSpeed",
		        .Keys       = {"LMB", "RMB"},
		        .Trigger    = "Continuous",
		    }
        },
		{
			.UICategory    = LInputCategory_t::kMisc,
			.AdvFeature    = false,
			.UIName        = "向上挣扎",
			.UIDescription = "尝试挣脱拥抱或抓取状态",
			.Event = {
		        .Event      = "StruggleUp",
		        .Keys       = {"W"},
		        .Trigger    = "Once",
		    }
        },
		{
			.UICategory    = LInputCategory_t::kMisc,
			.AdvFeature    = false,
			.UIName        = "向下挣扎",
			.UIDescription = "尝试挣脱拥抱或抓取状态",
			.Event = {
		        .Event      = "StruggleDown",
		        .Keys       = {"S"},
		        .Trigger    = "Once",
		    }
        },
		{
			.UICategory    = LInputCategory_t::kMisc,
			.AdvFeature    = false,
			.UIName        = "向左挣扎",
			.UIDescription = "尝试挣脱拥抱或抓取状态",
			.Event = {
		        .Event      = "StruggleLeft",
		        .Keys       = {"A"},
		        .Trigger    = "Once",
		    }
        },
		{
			.UICategory    = LInputCategory_t::kMisc,
			.AdvFeature    = false,
			.UIName        = "向右挣扎",
			.UIDescription = "尝试挣脱拥抱或抓取状态",
			.Event = {
		        .Event      = "StruggleRight",
		        .Keys       = {"D"},
		        .Trigger    = "Once",
		    }
        },

        //========================================================
	    //========================= A B I L I T I E S
	    //========================================================

        {
			.UICategory    = LInputCategory_t::kAbility,
			.AdvFeature    = false,
			.UIName        = "缩小爆发",
			.UIDescription = "释放缩小爆发，缩小周围所有人。",
			.Event = {
		        .Event      = "ShrinkOutburst",
		        .Keys       = {"LSHIFT", "F"},
		    }
        },
        {
			.UICategory    = LInputCategory_t::kAbility,
			.AdvFeature    = false,
			.UIName        = "体型储备（使用）",
			.UIDescription = "使用储存的体型储备（按住的时间越长，转化出的体型越多）。",
			.Event = {
		        .Event      = "SizeReserve",
		        .Keys       = {"E"},
		        .Trigger    = "Continuous",
		        .Duration   = 1.33f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kAbility,
			.AdvFeature    = false,
			.UIName        = "体型储备（显示）",
			.UIDescription = "显示一条包含已储存体型储备量的通知。",
			.Event = {
		        .Event      = "DisplaySizeReserve",
		        .Keys       = {"F"},
		        .Trigger    = "Continuous",
		        .Duration   = 1.33f,
		        .BlockInput = "Never"
		    }
        },
        {
			.UICategory    = LInputCategory_t::kAbility,
			.AdvFeature    = false,
			.UIName        = "增长（快速）",
			.UIDescription = "一次性的带动画成长爆发。",
			.Event = {
		        .Event      = "RapidGrowth",
		        .Keys       = {"LSHIFT", "1"},
		    }
        },
        {
			.UICategory    = LInputCategory_t::kAbility,
			.AdvFeature    = false,
			.UIName        = "缩小（快速）",
			.UIDescription = "一次性的带动画缩小爆发。",
			.Event = {
		        .Event      = "RapidShrink",
		        .Keys       = {"LSHIFT", "2"},
		    }
        },
        {
			.UICategory    = LInputCategory_t::kAbility,
			.AdvFeature    = false,
			.UIName        = "增长（手动）",
			.UIDescription = "缓慢持续成长。",
			.Event = {
		        .Event      = "ManualGrow",
		        .Keys       = {"UP", "LEFT"},
		        .Trigger    = "Continuous",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kAbility,
			.AdvFeature    = false,
			.UIName        = "缩小（手动）",
			.UIDescription = "缓慢持续缩小。",
			.Event = {
		        .Event      = "ManualShrink",
		        .Keys       = {"DOWN", "LEFT"},
		        .Trigger    = "Continuous",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kAbility,
			.AdvFeature    = false,
			.UIName        = "增大随从体型（手动）",
			.UIDescription = "缓慢持续成长。",
			.Event = {
		        .Event      = "ManualGrowOther",
		        .Keys       = {"LSHIFT", "UP", "LEFT"},
		        .Trigger    = "Continuous",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kAbility,
			.AdvFeature    = false,
			.UIName        = "随从缩小（手动）",
			.UIDescription = "缓慢持续缩小。",
			.Event = {
		        .Event      = "ManualShrinkOther",
		        .Keys       = {"LSHIFT", "DOWN", "LEFT"},
		        .Trigger    = "Continuous",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kAbility,
			.AdvFeature    = false,
			.UIName        = "成长（递增）",
			.UIDescription = "一次无动画的渐进式成长爆发。",
			.Event = {
		        .Event      = "ManualGrowOverTime",
		        .Keys       = {"NUMPAD8"},
		        .Trigger    = "Once",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kAbility,
			.AdvFeature    = false,
			.UIName        = "缩小（递增）",
			.UIDescription = "无动画的渐进式缩小爆发。",
			.Event = {
		        .Event      = "ManualShrinkOverTime",
		        .Keys       = {"NUMPAD4"},
		        .Trigger    = "Once",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kAbility,
			.AdvFeature    = false,
			.UIName        = "随从增长（增量）",
			.UIDescription = "一次无动画的渐进式成长爆发。",
			.Event = {
		        .Event      = "ManualGrowOtherOverTime",
		        .Keys       = {"NUMPAD5"},
		        .Trigger    = "Once",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kAbility,
			.AdvFeature    = false,
			.UIName        = "缩小随从体型（增量式）",
			.UIDescription = "无动画的渐进式缩小爆发。",
			.Event = {
		        .Event      = "ManualShrinkOtherOverTime",
		        .Keys       = {"NUMPAD2"},
		        .Trigger    = "Once",
		    }
        },
        {
			.UICategory    = LInputCategory_t::kAbility,
			.AdvFeature    = false,
			.UIName        = "保护小个子",
			.UIDescription = "激活“保护小家伙”技能，使你周围的其他人免疫体型伤害。",
			.Event = {
		        .Event      = "ProtectSmallOnes",
		        .Keys       = {"C"},
		        .Duration   = 1.0f,
		        .BlockInput = "Never"
		    }
        }
		
    };
}