#include "Main.h"

typedef void( __thiscall* FrameStageNotify_t )( void*, ClientFrameStage_t );
void __fastcall Hooked_FrameStageNotify( void* ecx, void* edx, ClientFrameStage_t curStage )
{
	BasePlayer* LocalPlayer = ( BasePlayer* )g_pClientEntityList->GetClientEntity( g_pEngineClient->GetLocalPlayer( ) );

	if (g_pEngineClient->IsInGame())
	{
		if (curStage == FRAME_UNDEFINED) return;
	}

	static bool once;

	if (LocalPlayer && LocalPlayer->m_lifeState() == 0)
	{
		if (g_CVars.Miscellaneous.CheatsBypass && g_CVars.Miscellaneous.ThirdPerson)
		{
			*(float*)((DWORD)LocalPlayer + 0xD14) = g_qThirdPerson.y; // pl + deadflag + 0x4

			// 1337 3rd p3rs0n cuz i didnt care to do the proper one
			if (once)
			{
				g_pEngineClient->ExecuteClientCmd( /*thirdperson*/XorStr<0x20, 12, 0x7A808928>("\x54\x49\x4B\x51\x40\x55\x43\x55\x5B\x46\x44" + 0x7A808928).s);
				once = false;
			}
			else once = true;
		}

		if (curStage == FRAME_NET_UPDATE_POSTDATAUPDATE_START) g_Prediction.SetVars(LocalPlayer, LocalPlayer->m_nTickBase());
	}

	CreateMoveVMT->Function< FrameStageNotify_t >( 32 )( ecx, curStage );

	if( !g_pEngineClient->IsInGame( ) ) return;

	for (auto Index = g_pGlobals->maxClients; Index >= 1; --Index)
	{
		BasePlayer* Entity = (BasePlayer*)g_pClientEntityList->GetClientEntity(Index);
		if (Entity == 0) continue;
		if (Index == g_pEngineClient->GetLocalPlayer()) continue;
		if (Entity->m_lifeState() != 0) continue;
		if (Entity->m_iHealth() > 0 && Entity->m_iHealth() < 500);

		if (!g_Whitelist.List(Index) && g_CVars.Aimbot.Resolver.Active) g_Resolver.Think(Entity);
	}

	if (curStage == FRAME_NET_UPDATE_POSTDATAUPDATE_END)
	{
		if (LocalPlayer != 0
			|| LocalPlayer->m_lifeState() == 0
			|| LocalPlayer->m_iHealth() > 0 && LocalPlayer->m_iHealth() < 500)
		{
			CTickRecord* record = &LocalData[0];

			if (record->m_SimulationTime > LocalPlayer->m_flSimulationTime()) record->m_SimulationTime = 0.f;

			if (record->m_SimulationTime != LocalPlayer->m_flSimulationTime())
			{
				for (int tick = 7; tick > 0; tick--) LocalData[tick] = LocalData[tick - 1];
				record->m_Origin = LocalPlayer->m_vecOrigin();
				record->m_SimulationTime = LocalPlayer->m_flSimulationTime();
			}
		}

		for (auto Index = g_pGlobals->maxClients; Index >= 1; --Index)
		{
			BasePlayer* Entity = (BasePlayer*)g_pClientEntityList->GetClientEntity(Index);
			if (Entity == 0) continue;
			if (Index == g_pEngineClient->GetLocalPlayer()) continue;
			if (Entity->m_lifeState() != 0) continue;
			if (Entity->m_iHealth() > 0 && Entity->m_iHealth() < 500);
			if (g_Whitelist.List(Index)) continue;

			CTickRecord* record = &pPlayerHistory[Index][0];
			CTickRecord* simulation = &pSimulationData[Index];
			if (record->m_SimulationTime > Entity->m_flSimulationTime()) record->m_SimulationTime = 0.f;

			if (record->m_SimulationTime != Entity->m_flSimulationTime())
			{
				for (int tick = 31; tick > 0; tick--) pPlayerHistory[Index][tick] = pPlayerHistory[Index][tick - 1];
				g_Stuff.StoreTickRecord(Entity, record);
				g_Stuff.StoreTickRecord(Entity, simulation);

				/*
				for (int i = 0; i < 15; i++)
				{
					if (record->m_AnimationLayer[i].nSequence != 0)
					{
						int activity = Entity->GetSequenceActivity(record->m_AnimationLayer[i].nSequence);
						if (activity > 900) printconsole("i: %i, act: %i", i, activity);
					}
				}
				*/
			}
		}
	}

	/*
	if (curStage == FRAME_RENDER_END)
	{
		for (auto Index = g_pGlobals->maxClients; Index >= 1; --Index)
		{
			BasePlayer* Entity = (BasePlayer*)g_pClientEntityList->GetClientEntity(Index);
			if (Entity == 0) continue;
			if (Index == g_pEngineClient->GetLocalPlayer()) continue;
			if (Entity->m_lifeState() != 0) continue;
			if (Entity->m_iHealth() > 0 && Entity->m_iHealth() < 500);			
		}
	}
	*/
}

typedef float( __stdcall* GetLastTimeStamp_t )( );
float __stdcall Hooked_GetLastTimeStamp( )
{
	EngineClientVMT->SetHookEnabled( false );

	float ret = g_pEngineClient->GetLastTimeStamp( );

	if( !g_pEngineClient->IsInGame( ) ) return -1.f;

	if( g_CVars.Aimbot.Interpolation.LagPrediction )
	{
		if( ( DWORD )_ReturnAddress( ) == 0x2438FF7A ) *( bool* )( ( DWORD ) 0x2438FF7A ) = false;
	}

	EngineClientVMT->SetHookEnabled( true );

	return ret;
}