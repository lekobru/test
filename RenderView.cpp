#include "Main.h"

typedef void( __thiscall* RenderView_t )( void*, CViewSetup* );
void __fastcall Hooked_RenderView( void* ecx, void* edx, CViewSetup &setup, bool drawViewmodel )
{
	BasePlayer* LocalPlayer = ( BasePlayer* )g_pClientEntityList->GetClientEntity( g_pEngineClient->GetLocalPlayer( ) );
	if( LocalPlayer )
	{
		setup.fov = 120.f;
		setup.fovViewmodel = 120.f;
		printconsole( "fov: %f, viewmodel: %f", setup.fov, setup.fovViewmodel );
	}

	g_pBaseClientDll->RenderView( setup, drawViewmodel );
}