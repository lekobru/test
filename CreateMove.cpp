#include "Main.h"
#include <limits>

DWORD dwReturnAddress = NULL;
DWORD dwCreateMove = 0x24087270;
static bool bSendPacket;
static bool LastChoked;
int sequence_number = 0;

float _clamp( float val, float minVal, float maxVal )
{
	if ( maxVal < minVal )
		return maxVal;
	else if( val < minVal )
		return minVal;
	else if( val > maxVal )
		return maxVal;
	else
		return val;
}

static bool pass = false;
static int queue = 0;
static bool angelfix = false;

/*
void AntiAim( BasePlayer* LocalPlayer, CUserCmd* pCmd, int LagValue )
{
	int MoveType = LocalPlayer->m_MoveType( );
	Vector Velocity = LocalPlayer->m_vecVelocity( );

	bool WallDTC = false;
	bool ret = true;

	if( g_CVars.Miscellaneous.AntiAim.Active )
	{
		for( int i = g_pGlobals->maxClients; i >= 1; i-- )
		{
			if( i == g_pEngineClient->GetLocalPlayer( ) ) continue;			
			BasePlayer* Ent = ( BasePlayer* )g_pClientEntityList->GetClientEntity( i );
			if( !Ent ) continue;
			if( !( *( int* )( ( DWORD ) Ent + 0x87 ) == 0 ) ) continue;
			if( Ent->m_iTeamNum( ) == LocalPlayer->m_iTeamNum( ) ) continue;

			ret = false;
		}

		if( g_CVars.Miscellaneous.AntiAim.TurnOff )
		{
			if( ret ) return;
		}

		if( MoveType == Valve::MoveType_t::MOVETYPE_LADDER )
		{
			bSendPacket = true;
			pCmd->viewangles.x = 180.f;
			pCmd->viewangles.y += 180.f;
			g_Stuff.MovementFix.FixMove( LocalPlayer, pCmd, angelfix );
		}
		else
		{
			if( g_CVars.Miscellaneous.AntiAim.AtTargets ) g_Stuff.AntiAim.AtTargets( LocalPlayer, pCmd );
			if( pCmd->buttons & IN_DUCK && Velocity.Length( ) < 300.f )
			{
				static bool twitch;
				static bool mode;
				static bool nigger;

				static bool edgetwitch;
				static bool edgemode;
				static bool edgenigger;

				if( g_CVars.Miscellaneous.AntiAim.DuckPitch == 1 ) pCmd->viewangles.x = 180.f; // normal
				else if( g_CVars.Miscellaneous.AntiAim.DuckPitch == 2 ) pCmd->viewangles.x = -179.990005f; // fakedown
				else if( g_CVars.Miscellaneous.AntiAim.DuckPitch == 3 ) pCmd->viewangles.x = 89; // down
				else if( g_CVars.Miscellaneous.AntiAim.DuckPitch == 4 ) pCmd->viewangles.x = -89; // up

				if( pass )
				{
					bSendPacket = true;
					if( g_CVars.Miscellaneous.AntiAim.WallDetection )
					{
						if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 0 
							|| g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 1 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 360.f ); // normal/fake
						else if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 2 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 180.f ); // fakeout
						else if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 3 )
						{
							edgetwitch = !edgetwitch;
							WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, ( edgetwitch ) ? 360.f : 180.f ); // jitter
						}
					}

					if( WallDTC ) pCmd->viewangles.x = 89;
					else
					{
						if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 0 ) pCmd->viewangles.y += 360.f; // forwards
						else if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 1 ) pCmd->viewangles.y += 180.f; // backwards
						else if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 2 ) pCmd->viewangles.y += 270.f; // sideways
						else if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 3 ) // jitter
						{
							twitch = !twitch;
							if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 0 ) pCmd->viewangles.y += ( twitch ) ? 180.f : 0.f; // normal
							else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 1 ) pCmd->viewangles.y += ( ( twitch ) ? 180.f : 0.f ) - 179.990005f; // synced
							else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 2 ) pCmd->viewangles.y = ( twitch ) ? 90.f : -90.f; // static
							else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 3 ) pCmd->viewangles.y = 180.f + ( ( twitch ) ? 90.f : -89.990005f ); // static synced
						}
					}

					nigger = true;
					if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 3 && !g_CVars.Miscellaneous.Fakelag.Active ) pass = true;
					else pass = !pass;
				}
				else
				{
					bSendPacket = false;
					mode = !twitch;
					edgemode = !edgetwitch;

					if( g_CVars.Miscellaneous.AntiAim.WallDetection )
					{
						if( g_CVars.Miscellaneous.Fakelag.Active && g_CVars.Miscellaneous.Fakelag.Mode == 1 )
						{
							if( edgenigger )
							{
								if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 1 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 180.f ); // fake
								else if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 2 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 360.f ); // fakeout
								edgenigger = false;
							}
							else
							{
								if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 1 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 360.f ); // fake
								else if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 2 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 180.f ); // fakeout
								edgenigger = true;
							}

							if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 3 )
							{
								edgemode = !edgemode;
								WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, ( edgemode ) ? 360.f : 180.f ); // jitter
							}
						}
						else
						{
							if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 1 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 180.f ); // fake
							else if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 2 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 360.f ); // fakeout
						}
					}

					if( WallDTC ) pCmd->viewangles.x = 89.f;
					else
					{
						if( g_CVars.Miscellaneous.Fakelag.Active && g_CVars.Miscellaneous.Fakelag.Mode == 1 )
						{
							if( nigger )
							{
								if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 0 ) // forwards
								{
									if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 0 ) pCmd->viewangles.y += 360.f; // normal
									else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 1 ) pCmd->viewangles.y += 181.f; // fake side 1
									else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 2 ) pCmd->viewangles.y += 179.f; // fake side 2
									else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 3 ) pCmd->viewangles.y += 180.f; // fake random
								}
								else if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 1 ) // backwards
								{
									if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 0 ) pCmd->viewangles.y += 180.f; // normal
									else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 1 ) pCmd->viewangles.y += 1.f; // fake side 1
									else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 2 ) pCmd->viewangles.y += 359.f; // fake side 2
									else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 3 ) pCmd->viewangles.y += 360.f; // fake random
								}
								else if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 2 ) // sideways
								{
									if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 0 ) pCmd->viewangles.y += 270.f; // normal
									else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 1 ) pCmd->viewangles.y += 91.f; // fake side 1
									else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 2 ) pCmd->viewangles.y += 89.f; // fake side 2
									else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 3 ) pCmd->viewangles.y += 90.f; // fake random
								}
								nigger = false;
							}
							else
							{
								if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 0 ) pCmd->viewangles.y += 360.f; // forwards
								else if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 1 ) pCmd->viewangles.y += 180.f; // backwards
								else if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 2 ) pCmd->viewangles.y += 270.f; // sideways
								nigger = true;
							}

							if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 3 ) // jitter
							{
								mode = !mode;
								if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 0 ) pCmd->viewangles.y += ( mode ) ? 180.f : 0.f; // normal
								else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 1 ) pCmd->viewangles.y += 180.f + ( ( mode ) ? -179.990005f : 0.f ); // synced
								else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 2 ) pCmd->viewangles.y = ( mode ) ? 90.f : -90.f; // static
								else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 3 ) pCmd->viewangles.y = 180.f + ( ( mode ) ? 90.f : -89.990005f ); // static synced
							}
						}
						else
						{
							if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 0 ) // forwards
							{
								if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 0 ) pCmd->viewangles.y += 360.f; // normal
								else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 1 ) pCmd->viewangles.y += 181.f; // fake side 1
								else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 2 ) pCmd->viewangles.y += 179.f; // fake side 2
								else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 3 ) pCmd->viewangles.y += 180.f; // fake random
							}
							else if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 1 ) // backwards
							{
								if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 0 ) pCmd->viewangles.y += 180.f; // normal
								else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 1 ) pCmd->viewangles.y += 1.f; // fake side 1
								else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 2 ) pCmd->viewangles.y += 359.f; // fake side 2
								else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 3 ) pCmd->viewangles.y += 360.f; // fake random
							}
							else if( g_CVars.Miscellaneous.AntiAim.DuckYaw == 2 ) // sideways
							{
								if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 0 ) pCmd->viewangles.y += 270.f; // normal
								else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 1 ) pCmd->viewangles.y += 91.f; // fake side 1
								else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 2 ) pCmd->viewangles.y += 89.f; // fake side 2
								else if( g_CVars.Miscellaneous.AntiAim.DuckVariation == 3 ) pCmd->viewangles.y += 90.f; // fake random
							}
						}
					}

					if( g_CVars.Miscellaneous.Fakelag.Active )
					{
						if( queue < ( LagValue - 1 ) )
							queue++;
						else
						{
							queue = 0;
							pass = true;
						}
					}
					else
					{
						pass = true;
					}
				}
				angelfix = false;
			}
			else
			{
				static bool twitch;
				static bool trick;
				static bool mode;
				static bool nigger;
				static bool fake2;

				static bool edgetwitch;
				static bool edgemode;
				static bool edgenigger;

				if( g_CVars.Miscellaneous.AntiAim.Pitch == 1 ) pCmd->viewangles.x = 180.f; // normal
				else if( g_CVars.Miscellaneous.AntiAim.Pitch == 2 ) pCmd->viewangles.x = -180.f; // inverse normal
				else if( g_CVars.Miscellaneous.AntiAim.Pitch == 3 ) pCmd->viewangles.x = 70.f; // safe
				else if( g_CVars.Miscellaneous.AntiAim.Pitch == 4 ) pCmd->viewangles.x = -179.990005f; // fakedown
				else if( g_CVars.Miscellaneous.AntiAim.Pitch == 5 ) pCmd->viewangles.x = ToFloat( 0x4C095456 ); // angel down: 0x4C095456
				else if( g_CVars.Miscellaneous.AntiAim.Pitch == 6 ) pCmd->viewangles.x = ToFloat( 0x4C09542A ); // angel up: 0x4C09542A

				if( g_CVars.Miscellaneous.AntiAim.Pitch > 4 ) angelfix = true;
				else angelfix = false;

				if( pass )
				{
					bSendPacket = true;

					if( g_CVars.Miscellaneous.AntiAim.Pitch == 7 ) pCmd->viewangles.x = ToFloat( 0x4C095456 ); // angel down: 0x4C095456
					else if( g_CVars.Miscellaneous.AntiAim.Pitch == 8 ) pCmd->viewangles.x = ToFloat( 0x4C09542A ); // angel up: 0x4C09542A
					else if( g_CVars.Miscellaneous.AntiAim.Pitch == 9 ) pCmd->viewangles.x = 0.f;
					else if( g_CVars.Miscellaneous.AntiAim.Pitch == 10 ) pCmd->viewangles.x = 0.f;

					if( g_CVars.Miscellaneous.AntiAim.WallDetection && Velocity.Length( ) < 300.f )
					{
						if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 0 
							|| g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 1 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 360.f ); // normal/fake
						else if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 2 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 180.f ); // fakeout
						else if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 3 )
						{
							edgetwitch = !edgetwitch;
							WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, ( edgetwitch ) ? 360.f : 180.f ); // jitter
						}
					}

					if( WallDTC ) pCmd->viewangles.x = 89.f;
					else
					{
						if( g_CVars.Miscellaneous.AntiAim.Yaw == 0 ) pCmd->viewangles.y += 360.f; // forwards
						else if( g_CVars.Miscellaneous.AntiAim.Yaw == 1 ) pCmd->viewangles.y += 180.f; // backwards
						else if( g_CVars.Miscellaneous.AntiAim.Yaw == 2 ) pCmd->viewangles.y += 270.f; // sideways
						else if( g_CVars.Miscellaneous.AntiAim.Yaw == 3 ) // jitter
						{
							twitch = !twitch;
							if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += ( twitch ) ? 180.f : 0.f; // normal
							else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y += 180.f + ( ( twitch ) ? -179.990005f : 0.f ); // synced
							else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y = ( twitch ) ? 90.f : -90.f; // static
							else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 180.f + ( ( twitch ) ? 90.f : -89.990005f ); // static synced
						}
						else if( g_CVars.Miscellaneous.AntiAim.Yaw == 4 ) pCmd->viewangles.y = 180.f; // static sideways
						else if( g_CVars.Miscellaneous.AntiAim.Yaw == 5 ) pCmd->viewangles.y = 0.f; // static reverse sideways
						else if( g_CVars.Miscellaneous.AntiAim.Yaw == 6 ) // towards enemy spawn
						{
							if( LocalPlayer->m_iTeamNum( ) == 2 ) pCmd->viewangles.y = 90.f;
							else if( LocalPlayer->m_iTeamNum( ) == 3 ) pCmd->viewangles.y = 270.f;
						}
						else if( g_CVars.Miscellaneous.AntiAim.Yaw == 7 ) // m3nly
						{
							if( g_CVars.Miscellaneous.AntiAim.Variation < 2 )
							{
								pCmd->viewangles.y += 90.f;
								float v7 = pCmd->viewangles.y;
								float v8 = 179.999893f; // ToFloat( 0x4333FFF9 ); //*(float *)&float_179_9999;
								float v9 = v7;
								float v10 = pCmd->viewangles.y + 179.999893;
								//NormalizeFloat(v11);
								float v12 = v10 - v9;
								//sub_6127C6E0();
								float v13 = .2f;//ToFloat( 0x3E4CCCCD ); //*( float* )&float_0_2;
								bool v14, v15;

								if( g_CVars.Miscellaneous.AntiAim.Variation == 1 )
								{
									v14 = 0;
									v15 = v12 == 0.0;
								}
								else
								{
									v14 = v12 > 0.0;
									v15 = v12 == 0.0;
								}
								if( ( v14 | v15 ) )
								{
									float v16 = pCmd->viewangles.y + v13;
									pCmd->viewangles.y = v16;
									//NormalizeFloat(v41);
									float v17 = v16;
									float v18 = pCmd->viewangles.y + v8;
									//NormalizeFloat(v19);
									v12 = v18 - v17;
									//sub_6127C6E0();
								}

								if( pCmd->command_number % 2 == 1 ) pCmd->viewangles.y += v8;
							}
							else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 )
							{
								pCmd->viewangles.y -= 155.f;
							}
							else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 )
							{								
								pCmd->viewangles.y -= 155.f;
							}
						}
						else if( g_CVars.Miscellaneous.AntiAim.Yaw == 8 ) // fake2
						{
							if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y += 180.f;
							else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y += 270.f;
							else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y += 90.f;
						}
						else if( g_CVars.Miscellaneous.AntiAim.Yaw == 9 ) // angel/lisp
						{
							twitch = !twitch;
							if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += ( twitch ) ? ( 696789.f * pCmd->random_seed * -1 ) : ( 696969.f * pCmd->random_seed );
							else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y += ( twitch ) ? 696789.f : 696969.f;
							else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y = ( twitch ) ? ( 696789.f * pCmd->random_seed ) : ( 696969.f * pCmd->random_seed );
							else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 696789.f;
						}
					}

					nigger = true;

					if( !( ( g_CVars.Miscellaneous.AntiAim.Yaw == 3 && !g_CVars.Miscellaneous.Fakelag.Active )
					 || ( g_CVars.Miscellaneous.AntiAim.Yaw == 7 && !g_CVars.Miscellaneous.Fakelag.Active )
					 || ( g_CVars.Miscellaneous.AntiAim.Yaw == 9 && g_CVars.Miscellaneous.AntiAim.Variation < 3 && !g_CVars.Miscellaneous.Fakelag.Active ) ) ) pass = !pass;
				}
				else
				{
					bSendPacket = false;
					mode = !twitch;
					edgemode = !edgetwitch;

					if( g_CVars.Miscellaneous.AntiAim.Pitch == 7 ) pCmd->viewangles.x = ToFloat( 0x4C09542A ); // angel up: 0x4C09542A 
					else if( g_CVars.Miscellaneous.AntiAim.Pitch == 8 ) pCmd->viewangles.x = ToFloat( 0x4C095456 ); // angel down: 0x4C095456
					else if( g_CVars.Miscellaneous.AntiAim.Pitch == 9 ) pCmd->viewangles.x = ToFloat( 0x4C095456 ); // angel down: 0x4C095456
					else if( g_CVars.Miscellaneous.AntiAim.Pitch == 10 ) pCmd->viewangles.x = ToFloat( 0x4C09542A ); // angel up: 0x4C09542A 

					if( g_CVars.Miscellaneous.AntiAim.DuckInAir && LocalPlayer->GetVelocity( ).z > 0 ) pCmd->buttons |= IN_DUCK;

					if( g_CVars.Miscellaneous.AntiAim.WallDetection && Velocity.Length( ) < 300.f )
					{
						if( g_CVars.Miscellaneous.Fakelag.Active && g_CVars.Miscellaneous.Fakelag.Mode == 1 )
						{
							if( edgenigger )
							{
								if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 1 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 180.f ); // fake
								else if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 2 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 360.f ); // fakeout
								edgenigger = false;
							}
							else
							{
								if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 1 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 360.f ); // fake
								else if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 2 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 180.f ); // fakeout
								edgenigger = true;
							}

							if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 3 )
							{
								edgemode = !edgemode;
								WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, ( edgemode ) ? 360.f : 180.f ); // jitter
							}
						}
						else
						{
							if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 1 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 180.f ); // fake
							else if( g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 2 ) WallDTC = g_Stuff.AntiAim.WallDetection( LocalPlayer, pCmd, 360.f ); // fakeout
						}
					}

					if( WallDTC ) pCmd->viewangles.x = 89.f;
					else
					{
						if( g_CVars.Miscellaneous.Fakelag.Mode == 1 )
						{
							if( g_CVars.Miscellaneous.Fakelag.Active )
							{
								if( nigger )
								{
									if( g_CVars.Miscellaneous.AntiAim.Yaw == 0 ) // forwards
									{
										if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += 360.f; // normal
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 1
										{
											if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 270.f; 
											else pCmd->viewangles.y += 181.f;
										}
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
										{
											if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 90.f; 
											else pCmd->viewangles.y += 179.f;
										}
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y += 180.f; // fake random
									}
									else if( g_CVars.Miscellaneous.AntiAim.Yaw == 1 ) // backwards
									{
										if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += 180.f; // normal
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 1
										{
											if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 90.f; 
											else pCmd->viewangles.y += 1.f;
										}
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
										{
											if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 270.f; 
											else pCmd->viewangles.y += 359.f;
										}
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y += 360.f; // fake random
									}
									else if( g_CVars.Miscellaneous.AntiAim.Yaw == 2 ) // sideways
									{
										if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += 270.f; // normal
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 2
										{
											if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 180.f;
											else pCmd->viewangles.y += 91.f;
										}
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
										{
											if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 360.f;
											else pCmd->viewangles.y += 89.f;
										}
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y += 90.f; // fake random
									}
									else if( g_CVars.Miscellaneous.AntiAim.Yaw == 4 ) // static sideways
									{
										if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y = 180.f; // normal
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 1
										{
											if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y = 90.f;
											else pCmd->viewangles.y = 1.f;
										}
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
										{
											if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y = 270.f;
											else pCmd->viewangles.y = 359.f;
										}
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 360.f; // fake random
									}
									else if( g_CVars.Miscellaneous.AntiAim.Yaw == 5 ) // static reverse sideways
									{
										if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y = 0.f; // normal
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 1
										{
											if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y = 270.f;
											else pCmd->viewangles.y = 181.f;
										}
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
										{
											if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y = 90.f;
											else pCmd->viewangles.y = 179.f;
										}
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 180.f; // fake random
									}
									else if( g_CVars.Miscellaneous.AntiAim.Yaw == 6 ) // towards enemy spawn
									{
										if( LocalPlayer->m_iTeamNum( ) == 2 )
										{
											if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y = 90.f; // normal
											else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y = 271.f; // fake side 2
											else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y = 269.f; // fake side 2
											else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 270.f; // fake random
										}
										else if( LocalPlayer->m_iTeamNum( ) == 3 )
										{
											if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y = 270.f; // normal
											else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y = 91.f; // fake side 2
											else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y = 89.f; // fake side 2
											else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 90.f; // fake random
										}
									}
									else if( g_CVars.Miscellaneous.AntiAim.Yaw == 7 ) // m3nly
									{
										if( g_CVars.Miscellaneous.AntiAim.Variation < 2 )
										{
											pCmd->viewangles.y += 90.f;
											float v7 = pCmd->viewangles.y;
											float v8 = 179.999893f; // ToFloat( 0x4333FFF9 ); //*(float *)&float_179_9999;
											float v9 = v7;
											float v10 = pCmd->viewangles.y + 179.999893;
											//NormalizeFloat(v11);
											float v12 = v10 - v9;
											//sub_6127C6E0();
											float v13 = .2f;//ToFloat( 0x3E4CCCCD ); //*( float* )&float_0_2;
											bool v14, v15;

											if( g_CVars.Miscellaneous.AntiAim.Variation == 1 )
											{
												v14 = 0;
												v15 = v12 == 0.0;
											}
											else
											{
												v14 = v12 > 0.0;
												v15 = v12 == 0.0;
											}
											if( ( v14 | v15 ) )
											{
												float v16 = pCmd->viewangles.y + v13;
												pCmd->viewangles.y = v16;
												//NormalizeFloat(v41);
												float v17 = v16;
												float v18 = pCmd->viewangles.y + v8;
												//NormalizeFloat(v19);
												v12 = v18 - v17;
												//sub_6127C6E0();
											}

											if( pCmd->command_number % 2 == 1 ) pCmd->viewangles.y += v8;
										}
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 )
										{
											pCmd->viewangles.y += 115.087936f;
										}
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 )
										{								
											pCmd->viewangles.y += 58.087936f;
										}
									}
									else if( g_CVars.Miscellaneous.AntiAim.Yaw == 8 ) // fake2
									{
										if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += 135.f;
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y += 315.f;
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y += 45.f;
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y += 225.f;
									}
									nigger = false;
								}
								else
								{
									if( g_CVars.Miscellaneous.AntiAim.Yaw == 0 ) pCmd->viewangles.y += 360.f; // forwards
									else if( g_CVars.Miscellaneous.AntiAim.Yaw == 1 ) pCmd->viewangles.y += 180.f; // backwards
									else if( g_CVars.Miscellaneous.AntiAim.Yaw == 2 ) pCmd->viewangles.y += 270.f; // sideways
									else if( g_CVars.Miscellaneous.AntiAim.Yaw == 4 ) pCmd->viewangles.y = 180.f; // static sideways
									else if( g_CVars.Miscellaneous.AntiAim.Yaw == 5 ) pCmd->viewangles.y = 0.f; // static reverse sideways
									else if( g_CVars.Miscellaneous.AntiAim.Yaw == 6 ) // towards enemy spawn
									{
										if( LocalPlayer->m_iTeamNum( ) == 2 ) pCmd->viewangles.y = 90.f;
										else if( LocalPlayer->m_iTeamNum( ) == 3 ) pCmd->viewangles.y = 270.f;
									}
									else if( g_CVars.Miscellaneous.AntiAim.Yaw == 7 ) // m3nly
									{
										if( g_CVars.Miscellaneous.AntiAim.Variation < 2 )
										{
											pCmd->viewangles.y += 90.f;
											float v7 = pCmd->viewangles.y;
											float v8 = 179.999893f; // ToFloat( 0x4333FFF9 ); //*(float *)&float_179_9999;
											float v9 = v7;
											float v10 = pCmd->viewangles.y + 179.999893;
											//NormalizeFloat(v11);
											float v12 = v10 - v9;
											//sub_6127C6E0();
											float v13 = .2f;//ToFloat( 0x3E4CCCCD ); //*( float* )&float_0_2;
											bool v14, v15;

											if( g_CVars.Miscellaneous.AntiAim.Variation == 1 )
											{
												v14 = 0;
												v15 = v12 == 0.0;
											}
											else
											{
												v14 = v12 > 0.0;
												v15 = v12 == 0.0;
											}
											if( ( v14 | v15 ) )
											{
												float v16 = pCmd->viewangles.y + v13;
												pCmd->viewangles.y = v16;
												//NormalizeFloat(v41);
												float v17 = v16;
												float v18 = pCmd->viewangles.y + v8;
												//NormalizeFloat(v19);
												v12 = v18 - v17;
												//sub_6127C6E0();
											}

											if( pCmd->command_number % 2 == 1 ) pCmd->viewangles.y += v8;
										}
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 )
										{
											pCmd->viewangles.y += 115.087936f;
										}
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 )
										{								
											pCmd->viewangles.y += 58.087936f;
										}
									}
									else if( g_CVars.Miscellaneous.AntiAim.Yaw == 8 ) // fake2
									{
										if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += 225.f;
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y += 45.f;
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y += 135.f;
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y += 315.f;
									}
									nigger = true;
								}

								if( g_CVars.Miscellaneous.AntiAim.Yaw == 3 ) // jitter
								{
									mode = !mode;
									if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += ( mode ) ? 180.f : 0.f; // normal
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y += 180.f + ( ( mode ) ? -179.990005f : 0.f ); // synced
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y = ( mode ) ? 90.f : -90.f; // static
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 180.f + ( ( mode ) ? 90.f : -89.990005f ); // static synced
								}
								else if( g_CVars.Miscellaneous.AntiAim.Yaw == 9 ) // angel/lisp
								{
									mode = !mode;
									if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += ( mode ) ? ( 696969.f * pCmd->random_seed * -1 ) : ( 696789.f * pCmd->random_seed );
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y += ( mode ) ? 696969.f : 696789.f;
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y = ( mode ) ? ( 696969.f * pCmd->random_seed ) : ( 696789.f * pCmd->random_seed );
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 696969.f;
								}
							}
							else
							{
								if( g_CVars.Miscellaneous.AntiAim.Yaw == 0 ) // forwards
								{
									if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += 360.f; // normal
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 1
									{
										if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 270.f; 
										else pCmd->viewangles.y += 181.f;
									}
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
									{
										if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 90.f; 
										else pCmd->viewangles.y += 179.f;
									}
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y += 180.f; // fake random
								}
								else if( g_CVars.Miscellaneous.AntiAim.Yaw == 1 ) // backwards
								{
									if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += 180.f; // normal
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 1
									{
										if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 90.f; 
										else pCmd->viewangles.y += 1.f;
									}
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
									{
										if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 270.f; 
										else pCmd->viewangles.y += 359.f;
									}
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y += 360.f; // fake random
								}
								else if( g_CVars.Miscellaneous.AntiAim.Yaw == 2 ) // sideways
								{
									if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += 270.f; // normal
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 2
									{
										if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 180.f;
										else pCmd->viewangles.y += 91.f;
									}
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
									{
										if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 360.f;
										else pCmd->viewangles.y += 89.f;
									}
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y += 90.f; // fake random
								}
								else if( g_CVars.Miscellaneous.AntiAim.Yaw == 4 ) // static sideways
								{
									if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y = 180.f; // normal
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 1
									{
										if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y = 90.f;
										else pCmd->viewangles.y = 1.f;
									}
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
									{
										if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y = 270.f;
										else pCmd->viewangles.y = 359.f;
									}
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 360.f; // fake random
								}
								else if( g_CVars.Miscellaneous.AntiAim.Yaw == 5 ) // static reverse sideways
								{
									if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y = 0.f; // normal
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 1
									{
										if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y = 270.f;
										else pCmd->viewangles.y = 181.f;
									}
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
									{
										if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y = 90.f;
										else pCmd->viewangles.y = 179.f;
									}
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 180.f; // fake random
								}
								else if( g_CVars.Miscellaneous.AntiAim.Yaw == 6 ) // towards enemy spawn
								{
									if( LocalPlayer->m_iTeamNum( ) == 2 )
									{
										if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y = 90.f; // normal
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y = 271.f; // fake side 2
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y = 269.f; // fake side 2
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 270.f; // fake random
									}
									else if( LocalPlayer->m_iTeamNum( ) == 3 )
									{
										if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y = 270.f; // normal
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y = 91.f; // fake side 2
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y = 89.f; // fake side 2
										else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 90.f; // fake random
									}
								}
								else if( g_CVars.Miscellaneous.AntiAim.Yaw == 7 ) // m3nly
								{
									if( g_CVars.Miscellaneous.AntiAim.Variation < 2 ) // jitteur
									{
										pCmd->viewangles.y += 90.f;
										float v7 = pCmd->viewangles.y;
										float v8 = 179.999893f; // ToFloat( 0x4333FFF9 ); //*(float *)&float_179_9999;
										float v9 = v7;
										float v10 = pCmd->viewangles.y + 179.999893;
										//NormalizeFloat(v11);
										float v12 = v10 - v9;
										//sub_6127C6E0();
										float v13 = .2f;//ToFloat( 0x3E4CCCCD ); //*( float* )&float_0_2;
										bool v14, v15;

										if( g_CVars.Miscellaneous.AntiAim.Variation == 1 )
										{
											v14 = 0;
											v15 = v12 == 0.0;
										}
										else
										{
											v14 = v12 > 0.0;
											v15 = v12 == 0.0;
										}
										if( ( v14 | v15 ) )
										{
											float v16 = pCmd->viewangles.y + v13;
											pCmd->viewangles.y = v16;
											//NormalizeFloat(v41);
											float v17 = v16;
											float v18 = pCmd->viewangles.y + v8;
											//NormalizeFloat(v19);
											v12 = v18 - v17;
											//sub_6127C6E0();
										}
									}
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 )
									{
										pCmd->viewangles.y += 115.087936f;
									}
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 )
									{								
										pCmd->viewangles.y += 58.087936f;
									}
								}
								else if( g_CVars.Miscellaneous.AntiAim.Yaw == 8 ) // fake2
								{
									fake2 = !fake2;
									if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += ( fake2 ) ? 135.f : 225.f;
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y += ( fake2 ) ? 315.f : 45.f;
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y += ( fake2 ) ? 45.f : 135.f;
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y += ( fake2 ) ? 225.f : 315.f;
								}
							}
						}
						else
						{
							if( g_CVars.Miscellaneous.AntiAim.Yaw == 0 ) // forwards
							{
								if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += 360.f; // normal
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 1
								{
									if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 270.f; 
									else pCmd->viewangles.y += 181.f;
								}
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
								{
									if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 90.f; 
									else pCmd->viewangles.y += 179.f;
								}
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y += 180.f; // fake random
							}
							else if( g_CVars.Miscellaneous.AntiAim.Yaw == 1 ) // backwards
							{
								if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += 180.f; // normal
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 1
								{
									if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 90.f; 
									else pCmd->viewangles.y += 1.f;
								}
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
								{
									if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 270.f; 
									else pCmd->viewangles.y += 359.f;
								}
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y += 360.f; // fake random
							}
							else if( g_CVars.Miscellaneous.AntiAim.Yaw == 2 ) // sideways
							{
								if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += 270.f; // normal
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 2
								{
									if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 180.f;
									else pCmd->viewangles.y += 91.f;
								}
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
								{
									if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y += 360.f;
									else pCmd->viewangles.y += 89.f;
								}
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y += 90.f; // fake random
							}
							else if( g_CVars.Miscellaneous.AntiAim.Yaw == 3 ) // jitter
							{
								if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += ( twitch ) ? 180.f : 0.f; // normal
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y += 180.f + ( ( twitch ) ? -179.990005f : 0.f ); // synced
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y = ( twitch ) ? 90.f : -90.f; // static
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 180.f + ( ( twitch ) ? 90.f : -89.990005f ); // static synced
							}
							else if( g_CVars.Miscellaneous.AntiAim.Yaw == 4 ) // static sideways
							{
								if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y = 180.f; // normal
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 1
								{
									if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y = 90.f;
									else pCmd->viewangles.y = 1.f;
								}
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
								{
									if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y = 270.f;
									else pCmd->viewangles.y = 359.f;
								}
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 360.f; // fake random
							}
							else if( g_CVars.Miscellaneous.AntiAim.Yaw == 5 ) // static reverse sideways
							{
								if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y = 0.f; // normal
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) // fake side 1
								{
									if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y = 270.f;
									else pCmd->viewangles.y = 181.f;
								}
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) // fake side 2
								{
									if( g_CVars.Miscellaneous.Fakelag.Active && LagValue > 6 ) pCmd->viewangles.y = 90.f;
									else pCmd->viewangles.y = 179.f;
								}
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 180.f; // fake random
							}
							else if( g_CVars.Miscellaneous.AntiAim.Yaw == 6 ) // towards enemy spawn
							{
								if( LocalPlayer->m_iTeamNum( ) == 2 )
								{
									if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y = 90.f; // normal
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y = 271.f; // fake side 2
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y = 269.f; // fake side 2
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 270.f; // fake random
								}
								else if( LocalPlayer->m_iTeamNum( ) == 3 )
								{
									if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y = 270.f; // normal
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y = 91.f; // fake side 2
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y = 89.f; // fake side 2
									else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 90.f; // fake random
								}
							}
							else if( g_CVars.Miscellaneous.AntiAim.Yaw == 7 ) // m3nly
							{
								if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) // jitteur
								{
									pCmd->viewangles.y += 90.f;
									float v7 = pCmd->viewangles.y;
									float v8 = 179.999893f; // ToFloat( 0x4333FFF9 ); //*(float *)&float_179_9999;
									float v9 = v7;
									float v10 = pCmd->viewangles.y + 179.999893;
									//NormalizeFloat(v11);
									float v12 = v10 - v9;
									//sub_6127C6E0();
									float v13 = .2f;//ToFloat( 0x3E4CCCCD ); //*( float* )&float_0_2;
									bool v14, v15;

									if( g_CVars.Miscellaneous.AntiAim.Variation == 1 )
									{
										v14 = 0;
										v15 = v12 == 0.0;
									}
									else
									{
										v14 = v12 > 0.0;
										v15 = v12 == 0.0;
									}
									if( ( v14 | v15 ) )
									{
										float v16 = pCmd->viewangles.y + v13;
										pCmd->viewangles.y = v16;
										//NormalizeFloat(v41);
										float v17 = v16;
										float v18 = pCmd->viewangles.y + v8;
										//NormalizeFloat(v19);
										v12 = v18 - v17;
										//sub_6127C6E0();
									}
								}
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 )
								{
									pCmd->viewangles.y += 115.087936f;
								}
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 )
								{								
									pCmd->viewangles.y += 58.087936f;
								}
							}
							else if( g_CVars.Miscellaneous.AntiAim.Yaw == 8 ) // fake2
							{
								fake2 = !fake2;
								if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += ( fake2 ) ? 135.f : 225.f;
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y += ( fake2 ) ? 315.f : 45.f;
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y += ( fake2 ) ? 45.f : 135.f;
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y += ( fake2 ) ? 225.f : 315.f;
							}
							else if( g_CVars.Miscellaneous.AntiAim.Yaw == 9 ) // angel/lisp
							{
								if( g_CVars.Miscellaneous.AntiAim.Variation == 0 ) pCmd->viewangles.y += ( mode ) ? ( 696969.f * pCmd->random_seed * -1 ) : ( 696789.f * pCmd->random_seed );
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 1 ) pCmd->viewangles.y += ( mode ) ? 696969.f : 696789.f;
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 2 ) pCmd->viewangles.y = ( mode ) ? ( 696969.f * pCmd->random_seed ) : ( 696789.f * pCmd->random_seed );
								else if( g_CVars.Miscellaneous.AntiAim.Variation == 3 ) pCmd->viewangles.y = 696969.f;
							}
						}
					}

					if( g_CVars.Miscellaneous.Fakelag.Active )
					{
						if( queue < ( LagValue - 1 ) )
							queue++;
						else
						{
							queue = 0;
							pass = true;
						}
					}
					else
					{
						pass = true;
					}
				}
			}
		}
	}
	else
	{
		if( g_CVars.Miscellaneous.Fakelag.Active )
		{
			if( pass )
			{
				bSendPacket = true;
				pass = !pass;
			}
			else
			{
				bSendPacket = false;
				if( queue < ( LagValue - 1 ) )
					queue++;
				else
				{
					queue = 0;
					pass = true;
				}
			}
		}
	}
}
*/




void AntiAimPitch( CUserCmd* pCmd, BasePlayer* LocalPlayer )
{
	switch( g_CVars.Miscellaneous.AntiAim.Pitch )
	{
		case 0: break;
		case 1: pCmd->viewangles.x = 180.f; break;																// normal
		case 2: pCmd->viewangles.x = -180.f; break; 															// inverse normal
		case 3: pCmd->viewangles.x = 70.f; break;																// safe
		case 4: pCmd->viewangles.x = -179.990005f; break; 														// fakedown
		case 5: pCmd->viewangles.x = 697049.f; break;															// lisp down
		case 6: pCmd->viewangles.x = 696871.f; break; 															// lisp up
		case 7: pCmd->viewangles.x = ( bSendPacket ) ? 697049.f : 696871.f; break; 								// fake lisp down
		case 8: pCmd->viewangles.x = ( bSendPacket ) ? 696871.f : 697049.f; break; 								// fake lisp up
		case 9: pCmd->viewangles.x = g_CVars.Miscellaneous.AntiAim.CustomPitch; break;
	}
}

static bool twitch, twitchfake, edgetwitch, edgetwitchfake;
static float yaw = 0.0f;

void AntiAimYaw(CUserCmd* pCmd, BasePlayer* LocalPlayer, bool fake, bool half)
{
	static int SpinCounter = 0;
	bool Side = false;

	static float YawCounter = pCmd->viewangles.y;



	const int Rates = 30 + 50;
	Vector Velocity = LocalPlayer->m_vecVelocity();

	if (fake)
	{
		switch (g_CVars.Miscellaneous.AntiAim.Yaw)
		{
		case 0:
		{
			switch (g_CVars.Miscellaneous.AntiAim.Variation)
			{
			case 0: break;
			case 1: pCmd->viewangles.y += (half) ? 270.f : 181.f; break;
			case 2: pCmd->viewangles.y += (half) ? 90.f : 179.f; break;
			case 3: pCmd->viewangles.y += 180.f; break;
			}
			break;
		}
		case 1:
		{
			switch (g_CVars.Miscellaneous.AntiAim.Variation)
			{
			case 0: pCmd->viewangles.y += 180.f; break;
			case 1: pCmd->viewangles.y += (half) ? 90.f : 1.f; break;
			case 2: pCmd->viewangles.y += (half) ? 270.f : 359.f; break;
			case 3: break;
			}
			break;
		}
		case 2:
		{
			switch (g_CVars.Miscellaneous.AntiAim.Variation)
			{
			case 0: pCmd->viewangles.y += 270.f; break;
			case 1: pCmd->viewangles.y += (half) ? 180.f : 91.f; break;
			case 2: pCmd->viewangles.y += (half) ? 360.f : 89.f; break;
			case 3: pCmd->viewangles.y += 90.f; break;
			}
			break;
		}
		case 3:
		{
			twitchfake = !twitch;
			twitchfake = !twitchfake;
			switch (g_CVars.Miscellaneous.AntiAim.Variation)
			{
			case 0: pCmd->viewangles.y += (twitchfake) ? 180.f : 0.f; break;
			case 1: pCmd->viewangles.y += 180.f + ((twitchfake) ? -179.990005f : 0.f); break;
			case 2: pCmd->viewangles.y = (twitchfake) ? 90.f : -90.f; break;
			case 3: pCmd->viewangles.y = 180.f + ((twitchfake) ? 90.f : -89.990005f); break;
			}
			break;
		}
		case 4:
		{
			switch (g_CVars.Miscellaneous.AntiAim.Variation)
			{
			case 0: pCmd->viewangles.y = 180.f; break;
			case 1: pCmd->viewangles.y = (half) ? 90.f : 1.f; break;
			case 2: pCmd->viewangles.y = (half) ? 270.f : 359.f; break;
			case 3: pCmd->viewangles.y = 360.f; break;
			}
			break;
		}
		case 5:
		{
			switch (g_CVars.Miscellaneous.AntiAim.Variation)
			{
			case 0: pCmd->viewangles.y = 360.f; break;
			case 1: pCmd->viewangles.y = (half) ? 270.f : 181.f; break;
			case 2: pCmd->viewangles.y = (half) ? 90.f : 179.f; break;
			case 3: pCmd->viewangles.y = 180.f; break;
			}
			break;
		}
		case 6:
		{
			switch (g_CVars.Miscellaneous.AntiAim.Variation)
			{
			case 0: pCmd->viewangles.y += g_CVars.Miscellaneous.AntiAim.FakeValue; break;
			case 1: pCmd->viewangles.y = g_CVars.Miscellaneous.AntiAim.FakeValue; break;
			}
			break;
		}
		case 7:
		{
			switch (g_CVars.Miscellaneous.AntiAim.Variation)
			{
				twitchfake = !twitch;
				twitchfake = !twitchfake;
				static bool perfectswitcher;
				if (queue == 0) perfectswitcher = !perfectswitcher;
			case 0: pCmd->viewangles.y += (twitchfake) ? -135.f : 45.f; break;
			case 1: pCmd->viewangles.y += (twitchfake) ? -90.f : 90.f; break;
			case 2: pCmd->viewangles.y += (perfectswitcher) ? -45.f : 45.f; break;
			case 3: pCmd->viewangles.y += (perfectswitcher) ? -90.f : 90.f; break;
			}
			break;
		}
		}
	}
	else
	{
		switch (g_CVars.Miscellaneous.AntiAim.Yaw)
		{
		case 0: break;
		case 1: pCmd->viewangles.y += 180.f; break;
		case 2: pCmd->viewangles.y += 270.f; break;
		case 3:
		{
			twitch = !twitch;
			switch (g_CVars.Miscellaneous.AntiAim.Variation)
			{
			case 0: pCmd->viewangles.y += (twitch) ? 180.f : 0.f; break;
			case 1: pCmd->viewangles.y += 180.f + ((twitch) ? -179.990005f : 0.f); break;
			case 2: pCmd->viewangles.y = (twitch) ? 90.f : -90.f; break;
			case 3: pCmd->viewangles.y = 180.f + ((twitch) ? 90.f : -89.990005f); break;
			}
			break;
		}
		case 4: pCmd->viewangles.y = 180.f; break;
		case 5: pCmd->viewangles.y = 0.f; break;
		case 6:
		{
			switch (g_CVars.Miscellaneous.AntiAim.Variation)
			{
			case 0: pCmd->viewangles.y += g_CVars.Miscellaneous.AntiAim.RealValue; break;
			case 1: pCmd->viewangles.y = g_CVars.Miscellaneous.AntiAim.RealValue; break;
			}
			break;
		}
		case 7:
		{
			twitch = !twitch;
			switch (g_CVars.Miscellaneous.AntiAim.Variation)
			{
			case 0: pCmd->viewangles.y += 180.f; break;
			case 1: pCmd->viewangles.y += 180.f; break;
			case 2: pCmd->viewangles.y += 180.f; break;
			case 3: pCmd->viewangles.y += 180.f; break;
			}
			break;
		}
		case 8:
		{
			switch (g_CVars.Miscellaneous.AntiAim.Variation)
			{

			case 0:
				bSendPacket = true;
				yaw += g_CVars.Miscellaneous.AntiAim.SpinSpeed;

				pCmd->viewangles.y = yaw;

				if (yaw > 360.0f)
					yaw = 0.0f;

			case 1: pCmd->viewangles.y -= 696805.f; break;
			case 2:pCmd->viewangles.y += 696805.f; break;
			case 3:
			{
				int value = (g_iGameTicks % 4);
				switch (value)
				{
				case 0: pCmd->viewangles.y = 697140.f; break;
				case 1: pCmd->viewangles.y = 697230.f; break;
				case 2: pCmd->viewangles.y = 696960.f; break;
				case 3: pCmd->viewangles.y = 697050.f; break;
				}
			}
			}
			break;
		}
		}
	}
}
	

void AntiAim( BasePlayer* LocalPlayer, CUserCmd* pCmd, int LagValue )
{
	int MoveType = LocalPlayer->m_MoveType( );
	Vector Velocity = LocalPlayer->m_vecVelocity( );

	bool WallDTC = false;
	bool ret = true;
	bool ShouldChoke = false;

	bool inair = !( LocalPlayer->m_fFlags( ) & FL_ONGROUND );

	int perfectrandomticksorder[] = { 14, 9, 12, 6, 10, 8, 13, 11, 14, 7 };
	static int perfectcounter = 0;

	int tmpLagticks;
	if( g_CVars.Miscellaneous.Fakelag.AirOnly )
	{
		tmpLagticks = ( inair ) ? LagValue : 1;
	}
	else
	{
		if (g_CVars.Miscellaneous.Fakelag.Mode == 3) tmpLagticks = perfectrandomticksorder[perfectcounter];
		else tmpLagticks = LagValue;
	}

	int DeltaTicks = clamp( abs( queue - tmpLagticks ), 0, 15 );

	if( g_CVars.Miscellaneous.Fakelag.Active )
	{
		if( g_CVars.Miscellaneous.Fakelag.Mode == 0 )
		{
			if( DeltaTicks > 0 ) ShouldChoke = true;
		}
		else if( g_CVars.Miscellaneous.Fakelag.Mode == 1 )
		{
			if( ( pCmd->command_number % 30 ) < 15 )
			{
				if( DeltaTicks > 0 ) ShouldChoke = true;
			}
		}
		else if( g_CVars.Miscellaneous.Fakelag.Mode == 2 )
		{
			float Velocity2D = Velocity.Length2D( ) * g_pGlobals->interval_per_tick;

			while( tmpLagticks - 2 <= 14 )
			{
				tmpLagticks -= 2;
				if( ( tmpLagticks * Velocity2D ) > 68.f ) break;

				tmpLagticks -= 1;
				if( ( tmpLagticks * Velocity2D ) > 68.f ) break;

				if( ( tmpLagticks * Velocity2D ) > 68.f ) break;

				tmpLagticks += 1;
				if( ( tmpLagticks * Velocity2D ) > 68.f ) break;

				tmpLagticks += 2;
				if( ( tmpLagticks * Velocity2D ) > 68.f ) break;

				tmpLagticks += 5;
			};

			if( DeltaTicks > 0 ) ShouldChoke = true;
		}
		else if (g_CVars.Miscellaneous.Fakelag.Mode == 3)
		{
			if (DeltaTicks > 0) ShouldChoke = true;
		}
	}
	else
	{
		if( g_CVars.Miscellaneous.AntiAim.Active )
		{
			static bool flip;
			flip = !flip;
			if( flip ) ShouldChoke = true;
		}
	}

	if( pass ) ShouldChoke = false;

	bSendPacket = ( ShouldChoke ) ? false : true;

	if( !bSendPacket )
	{
		if( queue >= 14 )
		{
			bSendPacket = true;
			queue = 0;
		}
		else ++queue;
	}
	else queue = 0;

	if( g_CVars.Miscellaneous.AntiAim.Active )
	{
		for( int i = g_pGlobals->maxClients; i >= 1; i-- )
		{
			if( i == g_pEngineClient->GetLocalPlayer( ) ) continue;			
			BasePlayer* Ent = ( BasePlayer* )g_pClientEntityList->GetClientEntity( i );
			if( !Ent ) continue;
			if( !( *( int* )( ( DWORD ) Ent + 0x87 ) == 0 ) ) continue;
			if (!g_CVars.Aimbot.FriendlyFire)
			{
				if (Ent->m_iTeamNum() == LocalPlayer->m_iTeamNum()) continue;
			}

			ret = false;
		}

		if( g_CVars.Miscellaneous.AntiAim.TurnOff )
		{
			if( ret ) return;
		}

		if( MoveType != Valve::MoveType_t::MOVETYPE_LADDER )
		{
			if (g_CVars.Miscellaneous.AtTargets.Type == 1) g_Stuff.AntiAim.AtTargets(LocalPlayer, pCmd);
			else if (g_CVars.Miscellaneous.AtTargets.Type == 2) g_Stuff.AntiAim.AtTargets2(LocalPlayer, pCmd);

			if (g_CVars.Miscellaneous.AntiAim.WallDetection && Velocity.Length() < 300.f)
			{
				if (g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 0) WallDTC = g_Stuff.AntiAim.WallDetection(LocalPlayer, pCmd, 0.f);
				else if (g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 1) WallDTC = g_Stuff.AntiAim.WallDetection(LocalPlayer, pCmd, (bSendPacket) ? 0.f : 180.f);
				else if (g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 2) WallDTC = g_Stuff.AntiAim.WallDetection(LocalPlayer, pCmd, (bSendPacket) ? 180.f : 0.f);
				else if (g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 3) WallDTC = g_Stuff.AntiAim.WallDetection(LocalPlayer, pCmd, (bSendPacket) ? g_CVars.Miscellaneous.AntiAim.RealEdge : g_CVars.Miscellaneous.AntiAim.FakeEdge);
				else if (g_CVars.Miscellaneous.AntiAim.WallDetectionMode == 4)
				{
					if (bSendPacket)
					{
						edgetwitch = !edgetwitch;
						WallDTC = g_Stuff.AntiAim.WallDetection(LocalPlayer, pCmd, (edgetwitch) ? 0.f : 180.f); // jitter
					}
					else
					{
						edgetwitchfake = !edgetwitch;
						edgetwitchfake = !edgetwitchfake;
						WallDTC = g_Stuff.AntiAim.WallDetection(LocalPlayer, pCmd, (edgetwitch) ? 0.f : 180.f); // jitter
					}
				}
			}

			if (WallDTC) pCmd->viewangles.x = g_CVars.Miscellaneous.AntiAim.EdgePitch;
			else
			{
				AntiAimPitch( pCmd, LocalPlayer );

				if (g_CVars.Miscellaneous.AntiAim.Flip == 2)
				{
					static bool bflip;
					static float update;
					float servertime = TICKS_TO_TIME(g_LagCompensation.ServerTick());

					if (servertime >= update)
					{
						update = servertime + g_pCvar->FindVar("mp_facefronttime")->GetFloat() *.5f;
						bflip = !bflip;
					}

					if (bSendPacket) AntiAimYaw(pCmd, LocalPlayer, bflip, false);
					else AntiAimYaw(pCmd, LocalPlayer, !bflip, true);
				}
				else
				{
					if (bSendPacket) AntiAimYaw(pCmd, LocalPlayer, false, false);
					else
					{
						if (g_CVars.Miscellaneous.AntiAim.Flip == 1)
						{
							static bool huj;

							if (queue == 1) huj = true;
							else huj = !huj;

							AntiAimYaw(pCmd, LocalPlayer, huj, true);
						}
						else AntiAimYaw(pCmd, LocalPlayer, true, true);
					}
				}

				if (g_CVars.Miscellaneous.AntiAim.DuckInAir)
				{
					static bool duck;

					if (pCmd->buttons & IN_DUCK && !inair)
					{
						if (!duck)
						{
							if (LocalPlayer->m_vecViewOffset().z == 47.f) duck = true;
						}
						else
						{
							if (LocalPlayer->m_vecViewOffset().z == 64.f) pCmd->buttons |= IN_DUCK;
							else if (LocalPlayer->m_vecViewOffset().z <= 63.f) pCmd->buttons &= ~IN_DUCK;
						}
					}
					else duck = false;
				}
			}
		}
	}

	pass = false;
}



void sendcmd( const char* input, ... )
{
	va_list va_alist;
	char buf[ 256 ];

	va_start( va_alist, input );
	vsprintf( buf, input, va_alist );
	va_end( va_alist );

	g_pEngineClient->ExecuteClientCmd( buf );
}

void ForceFullUpdate( BasePlayer* Ent )
{
	typedef void( __thiscall* ForceFullUpdate_t )( void* );
	( ( ForceFullUpdate_t )( ( DWORD ) BASE_ENGINE + 0x9E0D0 ) )( Ent );
}

void CorrectTickCount( CUserCmd* pCmd )
{
	if (!g_CVars.Aimbot.Interpolation.LagPrediction) return;
	if (g_Aimbot.TargetIndex == -1) return;

	int best_record = g_LagCompensation.bestrecord[g_Aimbot.TargetIndex];
	CTickRecord* record = &pPlayerHistory[g_Aimbot.TargetIndex][best_record];
	CTickRecord* prevrecord = &pPlayerHistory[g_Aimbot.TargetIndex][best_record + 1];
	CTickRecord simulation = pSimulationData[g_Aimbot.TargetIndex];

	bool lc = false;
	if (g_CVars.Aimbot.Interpolation.LagPrediction == 2 && (record->m_Origin - prevrecord->m_Origin).LengthSqr() > 4096.f) lc = true;

	int tick = TIME_TO_TICKS(lc ? simulation.m_SimulationTime : record->m_SimulationTime);//+TIME_TO_TICKS(g_LagCompensation.LerpTime());
	if (g_LagCompensation.CheckDelta(lc ? &simulation : record)) pCmd->tick_count = tick;
}

QAngle g_angles_previous;

QAngle angles_to_pixels(const QAngle& angles_begin, const QAngle& angles_end)
{
	auto sensitivity = g_pCvar->FindVar("sensitivity")->GetFloat();

	auto m_pitch = g_pCvar->FindVar("m_pitch")->GetFloat();
	auto m_yaw = g_pCvar->FindVar("m_yaw")->GetFloat();

	auto angles_distance = angles_begin - angles_end;

	angles_distance.x = g_Stuff.GuwopNormalize(angles_distance.x);
	angles_distance.y = g_Stuff.GuwopNormalize(angles_distance.y);
	angles_distance.z = g_Stuff.GuwopNormalize(angles_distance.z);

	auto pixel_move_x = (-angles_distance[0]) / (m_yaw * sensitivity);
	auto pixel_move_y = (angles_distance[1]) / (m_pitch * sensitivity);

	return { pixel_move_y, pixel_move_x, 0.f };
}

QAngle pixels_distance_to_angles_distance(const QAngle& pixels_distance)
{
	auto sensitivity = g_pCvar->FindVar("sensitivity")->GetFloat();

	auto m_pitch = g_pCvar->FindVar("m_pitch")->GetFloat();
	auto m_yaw = g_pCvar->FindVar("m_yaw")->GetFloat();

	auto angle_move_x = (-pixels_distance[0]) * (m_yaw * sensitivity);
	auto angle_move_y = (pixels_distance[1]) * (m_pitch * sensitivity);

	return { angle_move_y, angle_move_x, 0.f };
}

void SMAC(CUserCmd* pCmd)
{
	if (pCmd->viewangles != g_angles_previous)
	{
		auto sensitivity = g_pCvar->FindVar("sensitivity")->GetFloat();

		auto m_pitch = g_pCvar->FindVar("m_pitch")->GetFloat();
		auto m_yaw = g_pCvar->FindVar("m_yaw")->GetFloat();

		auto angles_pixels = angles_to_pixels(g_angles_previous, pCmd->viewangles);

		angles_pixels[0] = std::round(angles_pixels[0] / sensitivity) * sensitivity;
		angles_pixels[1] = std::round(angles_pixels[1] / sensitivity) * sensitivity;

		auto angles_distance = pixels_distance_to_angles_distance(angles_pixels);

		pCmd->viewangles = g_angles_previous + angles_distance;

		auto pixels = angles_to_pixels(g_angles_previous, pCmd->viewangles);

		pCmd->mousedx = pixels[0];
		pCmd->mousedy = pixels[1];

		pCmd->viewangles.x = g_Stuff.GuwopNormalize(pCmd->viewangles.x);
		pCmd->viewangles.y = g_Stuff.GuwopNormalize(pCmd->viewangles.y);
		pCmd->viewangles.z = g_Stuff.GuwopNormalize(pCmd->viewangles.z);
		g_angles_previous = pCmd->viewangles;
	}
}

void CoolExploit( CUserCmd* pCmd )
{
	bSendPacket = (sequence_number % 10) == 0;
	pCmd->command_number += 3 * MULTIPLAYER_BACKUP * sizeof(CUserCmd);
	*(int*)((DWORD)BASE_ENGINE + 0x39539C) += 3 * MULTIPLAYER_BACKUP * sizeof(CUserCmd); // lastoutgoingcommand
	CNetChannel* m_pNet = *(CNetChannel**)((DWORD)BASE_ENGINE + 0x390990);
	m_pNet->m_nOutSequenceNr += 3 * MULTIPLAYER_BACKUP * sizeof(CUserCmd);

	// hook senddatagram, m_ninsequencenr += 420;
}

typedef void( __thiscall* CreateMove_t )( void*, int, float, bool );
void __fastcall CreateMove(void* ecx, void* edx, int sequence_number, float input_sample_frametime, bool active)
{
	CreateMoveVMT->Function< CreateMove_t >(18)(edx, sequence_number, input_sample_frametime, active);

	BasePlayer* LocalPlayer = (BasePlayer*)g_pClientEntityList->GetClientEntity(g_pEngineClient->GetLocalPlayer());
	CSWeapon* Weapon = (CSWeapon*)LocalPlayer->GetActiveBaseCombatWeapon();
	if (!LocalPlayer) return;
	if (!g_pInput) return;

	bSendPacket = true;
	CUserCmd* pCmd = g_pInput->GetUserCmd(sequence_number);

	if (g_GUI.ShouldDisableInput())
	{
		pCmd->buttons &= ~IN_ATTACK;
		pCmd->buttons &= ~IN_ATTACK2;
		pCmd->buttons &= ~IN_FORWARD;
		pCmd->buttons &= ~IN_BACK;
		pCmd->buttons &= ~IN_MOVELEFT;
		pCmd->buttons &= ~IN_MOVERIGHT;
	}

	g_Stuff.sidemove_old = pCmd->sidemove;
	g_Stuff.forwardmove_old = pCmd->forwardmove;
	g_pEngineClient->GetViewAngles(g_Stuff.radarangles);
	g_Stuff.viewangles_old = pCmd->viewangles;
	g_Stuff.ForceCVars();

	g_iGameTicks++;
	g_TickCount = pCmd->tick_count;

	if (g_CVars.MovementRecorder.Active)
	{
		if (GetAsyncKeyState(VK_F6)) MovementRecorder.Situation = RECORDING; // record
		if (GetAsyncKeyState(VK_F7)) // save
		{
			g_Macro.CurrentName = /*demo_1*/XorStr<0x15, 7, 0xEF9CCFF8>("\x71\x73\x7A\x77\x46\x2B" + 0xEF9CCFF8).s;
			g_Macro.Save = true;
			g_Macro.Load = false;
		}
		if (GetAsyncKeyState(VK_F8)) // load
		{
			g_Macro.CurrentName = /*demo_1*/XorStr<0x3E, 7, 0x37290FEA>("\x5A\x5A\x2D\x2E\x1D\x72" + 0x37290FEA).s;
			g_Macro.Load = true;
			g_Macro.Save = false;
		}
		if (GetAsyncKeyState(VK_F9)) MovementRecorder.Situation = PLAYING; // play
		if (GetAsyncKeyState(VK_F10)) MovementRecorder.Situation = NOTHING; // stop playing/recording
		if (GetAsyncKeyState(VK_F11)) MovementRecorder.Situation = STARTPOS; // find startposition

		MovementRecorder.RecordMovement(pCmd, LocalPlayer, pCmd->viewangles);
	}

	if (LocalPlayer->m_lifeState() != 0) return; // something sometimes crashed so i had to put this shit lol

	if (g_CVars.Miscellaneous.BunnyHop) g_Stuff.BunnyHop(pCmd, LocalPlayer);
	if (g_CVars.Aimbot.AutoPistol)(pCmd);



	if (g_CVars.Miscellaneous.EdgeJump) g_Stuff.EdgeJump(pCmd, LocalPlayer);

	Vector ViewOffsetZ = *reinterpret_cast<Vector*>(reinterpret_cast<DWORD>(LocalPlayer)+0x0D4);

	("DT_BasePlayer", "ViewOffset[0]");

	if (g_CVars.Miscellaneous.AntiAim.FakeDuck)
	{
		BasePlayer* LocalPlayer = (BasePlayer*)g_pClientEntityList->GetClientEntity(g_pEngineClient->GetLocalPlayer());
		static bool isducked;

		if (pCmd->buttons & IN_DUCK && LocalPlayer->m_fFlags() & FL_ONGROUND)

		{
			if (isducked == false)
			{
				if (ViewOffsetZ.z == 47)
				{
					isducked = true;
				}
			}
			else
			{
				if (ViewOffsetZ.z == 64)
				{
					pCmd->buttons |= IN_DUCK;
				}
				else if (ViewOffsetZ.z <= 63)
				{
					pCmd->buttons &= ~IN_DUCK;
				}
			}
		}
		else
		{
			isducked = false;
		}
	}

	g_Prediction.Start(pCmd, LocalPlayer);
	EyePosition = LocalPlayer->EyePosition();

	if (g_CVars.Miscellaneous.AutoKnife) g_Stuff.Knifebot.Main(pCmd, LocalPlayer, Weapon);

	if (Weapon && Weapon->IsWeapon())
	{
		if (!g_bCL_Move)
		{
			if (g_CVars.Triggerbot.Active) g_Stuff.SeedTrigger(pCmd, LocalPlayer, Weapon);
			if (g_CVars.Aimbot.Active)
			{
				QAngle tmp = pCmd->viewangles;
				g_Aimbot.Main(pCmd, LocalPlayer);


				if (g_CVars.Aimbot.SnapLimiter && (g_CVars.Aimbot.AngleLimit <= 40 && !g_CVars.Aimbot.AntiSMAC))
				{
					float delta_x, delta_y, limit;
					delta_x = g_Stuff.GuwopNormalize(pCmd->viewangles.x - tmp.x);
					delta_y = g_Stuff.GuwopNormalize(pCmd->viewangles.y - tmp.y);

					if (g_CVars.Aimbot.AngleLimit >= 180) limit = 180;
					else limit = float(g_CVars.Aimbot.AngleLimit) + g_CVars.Aimbot.AngleLimitTens; // i was drunk here dont blame me for this

					if (!((delta_x < limit && delta_x > -limit) && (delta_y < limit && delta_y > -limit))) pCmd->viewangles = tmp;
				}
			}
		}

		if (pCmd->buttons & IN_ATTACK)
		{
			if (g_Stuff.IsReadyToShoot(LocalPlayer, Weapon))
			{
				if (g_Aimbot.TargetIndex != -1 && g_Resolver.ShouldLogShots[g_Aimbot.TargetIndex]) g_Resolver.shotsfired[g_Aimbot.TargetIndex] += 1;
				pass = true;
				queue = 0;

				bool trigger = (g_CVars.Triggerbot.Active && !g_CVars.Triggerbot.IsShooting);

				if (!g_CVars.Triggerbot.Active || trigger)
				{
					if (g_CVars.Accuracy.ForceSeed) g_Stuff.ForceSeed(pCmd);
					if (g_CVars.Accuracy.PerfectAccuracy)
					{
						switch (g_CVars.Accuracy.NoSpreadMode)
						{
						case 1: g_NoSpread.Main(pCmd, pCmd->viewangles, LocalPlayer, Weapon, g_CVars.Miscellaneous.AntiAim.Static); break;
						case 2: g_NoSpread.Iterative(pCmd, pCmd->viewangles, LocalPlayer, Weapon, g_CVars.Miscellaneous.AntiAim.Static); break;
						case 3: g_NoSpread.CoolNospreee(pCmd, pCmd->viewangles, LocalPlayer, Weapon, g_CVars.Miscellaneous.AntiAim.Static); break;
						default: g_NoSpread.Main(pCmd, pCmd->viewangles, LocalPlayer, Weapon, g_CVars.Miscellaneous.AntiAim.Static); break;
						}
						g_Stuff.NoRecoil(pCmd, LocalPlayer, g_CVars.Miscellaneous.AntiAim.Static);
					}
				}

				CorrectTickCount(pCmd);

				if (g_CVars.Aimbot.PerfectSilent) bSendPacket = false;
			}
			else
			{
				if (!g_CVars.Aimbot.AntiSMAC) AntiAim(LocalPlayer, pCmd, (g_CVars.Miscellaneous.Fakelag.InAttack) ? g_CVars.Miscellaneous.Fakelag.Value : 1);
				

				if (g_CVars.Aimbot.AutoPistol)
					pCmd->buttons &= ~IN_ATTACK;
			}
		}
		else
		{
			if (!g_CVars.Aimbot.AntiSMAC) AntiAim(LocalPlayer, pCmd, g_CVars.Miscellaneous.Fakelag.Value);
		}
	}

	if (g_CVars.Miscellaneous.AutoStrafe.Type == 1) g_Stuff.AutoStrafe(pCmd, LocalPlayer);
	else if (g_CVars.Miscellaneous.AutoStrafe.Type == 2) g_Stuff.LegitStrafe(pCmd);
	g_Stuff.MovementFix.FixMove(LocalPlayer, pCmd, false);

	g_Prediction.End(pCmd, LocalPlayer);

	if (g_CVars.Miscellaneous.AirStuck)
	{
		if (GetAsyncKeyState('F') & 1) g_CVars.Miscellaneous.AirStuckPress = !g_CVars.Miscellaneous.AirStuckPress;

		if (g_CVars.Miscellaneous.AirStuckPress)
		{
			if (!(pCmd->buttons & IN_ATTACK)) pCmd->tick_count = INT_MAX;
		}
	}
		if (g_CVars.Miscellaneous.LagExploit)
		{

			if (GetAsyncKeyState('Z'))

			{
				bSendPacket = (sequence_number % 10) == 0;
				pCmd->command_number += 3 * 150;
				*(int*)(GetModuleHandleA("engine.dll") + (DWORD)0x39539C) += 3 * 150;
				CNetChannel* m_pNet = *(CNetChannel**)0x20390990;
				m_pNet->m_nOutSequenceNr += 3 * 150;


			}
		}
		

		if (bSendPacket) g_qThirdPerson = pCmd->viewangles;
		else g_qThirdPerson_last = pCmd->viewangles;
		LastChoked = bSendPacket;

		if (g_CVars.Aimbot.AntiSMAC) SMAC(pCmd);

		pCmd->forwardmove = clamp(pCmd->forwardmove, -400.f, 400.f);
		pCmd->sidemove = clamp(pCmd->sidemove, -400.f, 400.f);
		pCmd->upmove = clamp(pCmd->upmove, -320.f, 320.f);

		static QAngle angles_backup;
		static bool bMouse_old, once;

		if (bMouse != bMouse_old && bMouse)
		{
			g_pEngineClient->GetViewAngles(angles_backup);
			bMouse_old = bMouse;
		}

		if (bMouse != bMouse_old && !bMouse)
		{
			g_pEngineClient->SetViewAngles(angles_backup);
			bMouse_old = bMouse;
		}
	}



void __declspec( naked ) __fastcall Hooked_CreateMove( void* ecx, void* edx, int sequence_number, float input_sample_frametime, bool active )
{
	__asm
	{
		push    ebp
		mov     ebp, esp

		mov     bSendPacket, bl

		movzx	eax, active
		push	eax
		mov		eax, input_sample_frametime
		push	eax
		mov		eax, sequence_number
		push	eax
		call    CreateMove

		mov     bl, bSendPacket

		mov     esp, ebp
		pop     ebp

		retn    0xC
	}
}