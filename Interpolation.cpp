#include "Main.h"

typedef void ( __thiscall *Interpolation_t )( void*, float, float );
typedef void ( __thiscall *SetInterpolationAmount_t )( void*, float );
typedef bool ( __thiscall *Interpolate_t )( void*, float );
typedef int ( __thiscall *BaseInterpolatePart1_t )( void*, float, Vector, QAngle, int );

Interpolation_t Interpolation;
SetInterpolationAmount_t SetInterpolationAmount;
Interpolate_t Interpolate;
BaseInterpolatePart1_t BaseInterpolatePart1;

void __fastcall Hooked_ClientInterpolation( void* ptr, int edx, float currentTime, float interpolation_amount )
{
	Interpolation( ptr, currentTime, .1f);

	//printf( "curtime: %f, interp: %f\n", currentTime, interpolation_amount );
}

void __fastcall Hooked_SetInterpolationAmount( void* ptr, int edx, float seconds )
{
	SetInterpolationAmount( ptr, .1f );
}

bool __fastcall Hooked_Interpolate( void* ptr, int edx, float currentTime )
{
	return Interpolate( ptr, currentTime );
}

int __fastcall Hooked_BaseInterpolatePart1( void* thisptr, int edx, float &currentTime, Vector &oldOrigin, QAngle &oldAngles, int &bNoMoreChanges )
{
	return 0;//BaseInterpolatePart1( thisptr, currentTime, oldOrigin, oldAngles, bNoMoreChanges );
}


void ClientInterpolation( void )
{
	//Interpolation = ( Interpolation_t ) g_Detour.DetourFunction( ( ( DWORD ) BASE_CLIENT + 0x39D40 ), Hooked_ClientInterpolation );
	//SetInterpolationAmount = ( SetInterpolationAmount_t ) g_Detour.DetourFunction( ( ( DWORD ) BASE_CLIENT + 0x34670 ), Hooked_SetInterpolationAmount );
	//Interpolate = ( Interpolate_t ) g_Detour.DetourFunction( ( ( DWORD ) BASE_CLIENT + 0x4C250 ), Hooked_Interpolate );
	//BaseInterpolatePart1 = ( BaseInterpolatePart1_t ) g_Detour.DetourFunction( ( ( DWORD ) BASE_CLIENT + 0x47170 ), Hooked_BaseInterpolatePart1 );
}

/*
	client + 0x4C250 -> C_BaseEntity::Interpolate
	client + 0x47170 -> C_BaseEntity::BaseInterpolatePart1
	client + 0x44CF0 -> C_BaseEntity::Interp_Interpolate
*/

