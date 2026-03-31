/************************************************************************
*					Portable v34 SDK by InUrFace						*
*							15. 03. 2014								*
*					 Not for commercial purposes						*
*																		*
*																		*
************************************************************************/
#ifndef __SDK_INCLUDES_H__
#define __SDK_INCLUDES_H__

//Macro redefinition and double -> float 
#pragma warning( disable : 4005 4244 )

#include <Windows.h>

#define Index2Offset( index ) ( DWORD )( ( int )( index * 0x4 ) )

#pragma comment( lib, "SDK/tier1.lib" )
#include "SDK/NetvarManager.h"
#include "SDK/Buttons.h"
#include "SDK/BaseClient.h"
#include "SDK/INetChannelInfo.h"
#include "SDK/EngineClient.h"
#include "SDK/ClientEntityList.h"
#include "SDK/Physics.h"
#include "SDK/Prediction.h"
#include "SDK/MaterialSystem.h"
#include "SDK/ModelInfo.h"
#include "SDK/MoveHelper.h"
#include "SDK/Input.h"
#include "SDK/DebugOverlay.h"
#include "SDK/IPanel.h"
#include "SDK/ISurface.h"
#include "SDK/GameMovement.h"
#include "SDK/Cvar.h"
#include "SDK/CSPlayer.h"
#include "SDK/CSWeapon.h"
#include "SDK/IVModelRender.h"
#include "SDK/IVRenderView.h"
#include "SDK/InterfaceManager.h"
#include "SDK/EngineTrace.h"

/*
#include "SourceSDK/cdll_int.h"
#include "SourceSDK/cl_dll/imessagechars.h"
#include "SourceSDK/cl_dll/iclientmode.h"
#include "SourceSDK/cl_dll/cliententitylist.h"
#include "SourceSDK/cl_dll/cdll_client_int.h"
#include "SourceSDK/cl_dll/cbase.h"
#include "SourceSDK/bone_setup.h"
#include "SourceSDK/cl_dll/c_baseanimating.h"
#include "SourceSDK/cl_dll/c_basecombatweapon.h"
#include "SourceSDK/cl_dll/c_basecombatcharacter.h"
#include "SourceSDK/cl_dll/c_baseplayer.h"
#include "SourceSDK/cl_dll/enginesprite.h"
#include "SourceSDK/icliententitylist.h"
#include "SourceSDK/engine/ivmodelrender.h"
#include "SourceSDK/engine/ivdebugoverlay.h"
#include "SourceSDK/materialsystem/imaterialsystemstub.h"
#include "SourceSDK/engine/ivmodelinfo.h"
#include "SourceSDK/ienginevgui.h"
#include "SourceSDK/vgui/IClientPanel.h"
#include "SourceSDK/vgui/IPanel.h"
#include "SourceSDK/vgui/ISurface.h"
#include "SourceSDK/vgui_controls/Panel.h"
#include "SourceSDK/engine/IEngineTrace.h"
#include "SourceSDK/IGameUIFuncs.h"
#include "SourceSDK/VGuiMatSurface/IMatSystemSurface.h"
#include "SourceSDK/input.h"
#include "SourceSDK/game_shared/usermessages.h"
#include "SourceSDK/game_shared/basecombatweapon_shared.h"
#include "SourceSDK/game_shared/takedamageinfo.h"
#include "SourceSDK/game_shared/IEffects.h"
#include "SourceSDK/dlight.h"
#include "SourceSDK/iefx.h" 
#include "SourceSDK/igameevents.h"
#include "SourceSDK/materialsystem/itexture.h"
#include "SourceSDK/materialsystem/IMaterialVar.h"
#include "SourceSDK/vgui/ILocalize.h"
#include "SourceSDK/view_shared.h"
#include "SourceSDK/cl_dll/iviewrender.h"
#include "SourceSDK/cl_dll/viewrender.h"
#include "SourceSDK/cl_dll/game_controls/commandmenu.h"
#include "SourceSDK/istudiorender.h"
#include "SourceSDK/cl_dll/hudelement.h"
#include "SourceSDK/GameUI/IGameConsole.h"
#include "SourceSDK/icvar.h"
#include "SourceSDK/tier1/convar.h"
#include "SourceSDK/inetchannelinfo.h"
#include "SourceSDK/dlls/iplayerinfo.h"
#include "SourceSDK/igameresources.h"
#include "SourceSDK/game_shared/gamemovement.h"
#include "SourceSDK/game_shared/imovehelper.h"
#include "SourceSDK/cl_dll/prediction.h"
#include "SourceSDK/vgui/IScheme.h"
*/

#endif //__SDK_INCLUDES_H__