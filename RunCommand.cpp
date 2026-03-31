#include "Main.h"

typedef void(__thiscall* RunCommand_t)(void*, BasePlayer*, CUserCmd*, IMoveHelper*);
void __fastcall Hooked_RunCommand(void* ecx, void* edx, BasePlayer* LocalPlayer, CUserCmd* pCmd, IMoveHelper* MoveHelper)
{
	g_Prediction.Move = MoveHelper;
	static int tick_count = 0;
	bool norun = (tick_count == pCmd->tick_count);
	tick_count = pCmd->tick_count;

	g_Prediction.GetVars(LocalPlayer, LocalPlayer->m_nTickBase());

	if (g_CVars.Miscellaneous.Speedhack && GetAsyncKeyState(0x45)) // fks up with tickcount correction
	{
		if (norun)
		{
			g_Prediction.Start(pCmd, LocalPlayer);
			g_Prediction.End(pCmd, LocalPlayer);
		}
		else PredictionVMT->Function< RunCommand_t >(19)(ecx, LocalPlayer, pCmd, MoveHelper);
	}
	else PredictionVMT->Function< RunCommand_t >(19)(ecx, LocalPlayer, pCmd, MoveHelper);
}

typedef void(__thiscall* Update_t)(void*, bool, bool, int, int);
void __fastcall Hooked_Update(void* ecx, void* edx, bool received_new_world_update, bool validframe, int incoming_acknowledged, int outgoing_command)
{
	PredictionVMT->Function< Update_t >(23)(ecx, true, validframe, incoming_acknowledged, outgoing_command);
}