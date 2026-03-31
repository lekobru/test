#include "Main.h"

Aimbot g_Aimbot;

bool Aimbot::CheckVisible( Vector& vecAbsStart, Vector& vecAbsEnd, BasePlayer* Target, BasePlayer* LocalPlayer )
{
	CSWeapon* Weapon = ( CSWeapon* ) LocalPlayer->GetActiveBaseCombatWeapon( );
	if( !Weapon ) return false;

	trace_t Trace;
	Ray_t Ray;
	TraceFilterSkipTwoEntities TraceFilter( Target, 0 );

	Ray.Init( vecAbsStart, vecAbsEnd );
	g_pEngineTrace->TraceRay( Ray, 0x46004003, ( ITraceFilter* )&TraceFilter, &Trace );
	return ( Trace.fraction == 1.f );
}

bool Aimbot::CheckVisibleAWallCheck( Vector& vecAbsStart, Vector& vecAbsEnd, BasePlayer* Target, BasePlayer* LocalPlayer )
{
	CSWeapon* Weapon = ( CSWeapon* ) LocalPlayer->GetActiveBaseCombatWeapon( );
	if( !Weapon ) return false;

	trace_t Trace;
	Ray_t Ray;
	TraceFilterSkipTwoEntities traceFilter( Target, 0 );

	if( g_CVars.Aimbot.AutoWall )
	{
		BaseEntity* pPlayerHit = nullptr;
		if( GetTotalDamage( LocalPlayer, Weapon, &pPlayerHit ) >= g_CVars.Aimbot.MinDamage ) return true;
		else
		{
			Ray.Init( vecAbsStart, vecAbsEnd );
			g_pEngineTrace->TraceRay( Ray, 0x46004003, ( ITraceFilter* )&traceFilter, &Trace );
			return ( Trace.fraction == 1.f );
		}
	}
	else
	{
		Ray.Init( vecAbsStart, vecAbsEnd );
		g_pEngineTrace->TraceRay( Ray, 0x46004003, ( ITraceFilter* )&traceFilter, &Trace );
		return ( Trace.fraction == 1.f );
	}
}

matrix3x4_t ConstructMatrixFromOriginAndAngles( Vector origin, QAngle angles )
{
	matrix3x4_t matrix;
	Vector forward, left, up;

	AngleVectors( angles, &forward, &left, &up );

	matrix[ 0 ][ 0 ] = forward[ 0 ];
	matrix[ 1 ][ 0 ] = forward[ 1 ];
	matrix[ 2 ][ 0 ] = forward[ 2 ];

	matrix[ 0 ][ 1 ] = left[ 0 ];
	matrix[ 1 ][ 1 ] = left[ 1 ];
	matrix[ 2 ][ 1 ] = left[ 2 ];

	matrix[ 0 ][ 2 ] = up[ 0 ];
	matrix[ 1 ][ 2 ] = up[ 1 ];
	matrix[ 2 ][ 2 ] = up[ 2 ];

	matrix[ 0 ][ 3 ] = origin.x;
	matrix[ 1 ][ 3 ] = origin.y;
	matrix[ 2 ][ 3 ] = origin.z;

	return matrix;
}

void AdjustYawPosition( BasePlayer* Ent, Vector& adj, float addYaw )
{
	CTickRecord current = pPlayerHistory[Ent->entindex()][0];
	Vector pos( adj ), tmp(current.m_Origin), vMin, vMax, vForward;
	QAngle ang, fix;
	float fApproxDist;

	matrix3x4_t matrix = ConstructMatrixFromOriginAndAngles( tmp, QAngle( 0, current.m_EyeAngles.y, 0 ) );
	VectorTransform( g_Aimbot.mins[ Ent->entindex( ) ], matrix, vMin );
	VectorTransform( g_Aimbot.maxs[ Ent->entindex( ) ], matrix, vMax );
	
	tmp = ( vMax + vMin ) * .5f;
	tmp.z = pos.z;

	VectorAngles( pos - tmp, ang );
	fApproxDist = tmp.DistTo( pos );

	fix = QAngle( 0, g_Stuff.GuwopNormalize( ang.y + addYaw ), 0 );
	AngleVectors( fix, &vForward );
	tmp += vForward * fApproxDist;
	adj = tmp;
}

int GetBestRecord( BasePlayer* Entity ) 
{
	float diff, v8, best_diff = 1000.f;
    int tick = -1;

    for( int i = 31; i >= 0; --i )
	{
		diff = abs( pPlayerHistory[ Entity->entindex( ) ][ i ].m_SimulationTime ); //- m_LastBodyYawUpdate[ Entity->entindex( ) ] );

        if( best_diff > diff )
		{
            best_diff = diff;
            tick = i;
        }
    }

    if( tick == -1 ) return 0;

	static ConVar* cvar_cl_interp = g_pCvar->FindVar( /*cl_interp*/XorStr<0x24,10,0x7F9B18B0>("\x47\x49\x79\x4E\x46\x5D\x4F\x59\x5C"+0x7F9B18B0).s );
	static ConVar* cvar_cl_updaterate = g_pCvar->FindVar( /*cl_updaterate*/XorStr<0xC6,14,0xD9FFF99F>("\xA5\xAB\x97\xBC\xBA\xAF\xAD\xB9\xAB\xBD\xB1\xA5\xB7"+0xD9FFF99F).s );
	static ConVar* cvar_cl_interp_ratio = g_pCvar->FindVar( /*cl_interp_ratio*/XorStr<0xBF,16,0x298E884B>("\xDC\xAC\x9E\xAB\xAD\xB0\xA0\xB4\xB7\x97\xBB\xAB\xBF\xA5\xA2"+0x298E884B).s );
	static ConVar* cvar_sv_minupdaterate = g_pCvar->FindVar( /*sv_minupdaterate*/XorStr<0xF6,17,0x99ECD573>("\x85\x81\xA7\x94\x93\x95\x89\x8D\x9A\x9E\x74\x64\x70\x62\x70\x60"+0x99ECD573).s );
	static ConVar* cvar_sv_maxupdaterate = g_pCvar->FindVar( /*sv_maxupdaterate*/XorStr<0x6A,17,0x6C62999F>("\x19\x1D\x33\x00\x0F\x17\x05\x01\x16\x12\x00\x10\x04\x16\x0C\x1C"+0x6C62999F).s );
	static ConVar* cvar_sv_client_min_interp_ratio = g_pCvar->FindVar( /*sv_client_min_interp_ratio*/XorStr<0x9B,27,0x783554E3>("\xE8\xEA\xC2\xFD\xF3\xC9\xC4\xCC\xD7\xFB\xC8\xCF\xC9\xF7\xC0\xC4\xDF\xC9\xDF\xDE\xF0\xC2\xD0\xC6\xDA\xDB"+0x783554E3).s );
	static ConVar* cvar_sv_client_max_interp_ratio = g_pCvar->FindVar( /*sv_client_max_interp_ratio*/XorStr<0xAF,27,0xED44D950>("\xDC\xC6\xEE\xD1\xDF\xDD\xD0\xD8\xC3\xE7\xD4\xDB\xC3\xE3\xD4\xD0\xCB\xA5\xB3\xB2\x9C\xB6\xA4\xB2\xAE\xA7"+0xED44D950).s );

	float cl_interp = cvar_cl_interp->GetFloat( );
	int cl_updaterate = cvar_cl_updaterate->GetInt( ),
	sv_maxupdaterate = cvar_sv_maxupdaterate->GetInt( ),
	sv_minupdaterate = cvar_sv_minupdaterate->GetInt( ),
	cl_interp_ratio = cvar_cl_interp_ratio->GetInt( ),
	sv_client_min_interp_ratio = cvar_sv_client_min_interp_ratio->GetInt( ),
	sv_client_max_interp_ratio = cvar_sv_client_max_interp_ratio->GetInt( );

	if( sv_client_min_interp_ratio > cl_interp_ratio ) cl_interp_ratio = sv_client_min_interp_ratio;
	if( cl_interp_ratio > sv_client_max_interp_ratio ) cl_interp_ratio = sv_client_max_interp_ratio;
	if( sv_maxupdaterate <= cl_updaterate ) cl_updaterate = sv_maxupdaterate;
	if( sv_minupdaterate > cl_updaterate ) cl_updaterate = sv_minupdaterate;

	float interp = cl_interp_ratio / cl_updaterate;
	if( interp > cl_interp ) cl_interp = interp;

    v8 = pPlayerHistory[ Entity->entindex( ) ][ 0 ].m_SimulationTime + cl_interp - pPlayerHistory[ Entity->entindex( ) ][ tick ].m_SimulationTime;
    if( abs( v8 ) > 0.15f ) return 0;

    return tick;
}

void Aimbot::GetHitbox( int iHitbox, BasePlayer* Entity )
{
	matrix3x4_t matrix[128];
	if( !( Entity->SetupBones( matrix, 128, 0x100, g_pGlobals->curtime) ) ) return; // pPlayerHistory[ Entity->entindex( ) ][ 0 ].m_UpdateTime
	void* pModel = Entity->GetModel( );
	if( !pModel ) return;
	studiohdr_t* studiohdr = g_pModelInfo->GetStudiomodel( pModel );
	mstudiohitboxset_t* studiohitboxset = studiohdr->pHitboxSet( Entity->m_nHitboxSet( ) );	
	if( !studiohitboxset ) return;
	mstudiobbox_t* studiobbox = studiohitboxset->pHitbox( iHitbox );
	if( !studiobbox ) return;

	float pointscale = g_CVars.Aimbot.PointScale / 100;
	float scalecenter = g_pGlobals->interval_per_tick * pointscale;

	mins[ Entity->entindex( ) ] = studiobbox->bbmin;
	maxs[ Entity->entindex( ) ] = studiobbox->bbmax;

	Vector points[] = { ((studiobbox->bbmin + studiobbox->bbmax) * .5f),
		Vector(studiobbox->bbmin.x + (studiobbox->bbmax.x * (1 - pointscale) * .5f), studiobbox->bbmin.y + (studiobbox->bbmax.y * (1 - pointscale)), studiobbox->bbmin.z + (studiobbox->bbmax.z * (1 - pointscale))),
		Vector(studiobbox->bbmin.x + (studiobbox->bbmax.x * (1 - pointscale) * .5f), studiobbox->bbmax.y - (studiobbox->bbmax.y * (1 - pointscale)), studiobbox->bbmin.z + (studiobbox->bbmax.z * (1 - pointscale))),
		Vector(studiobbox->bbmax.x - (studiobbox->bbmax.x * (1 - pointscale) * .5f), studiobbox->bbmax.y - (studiobbox->bbmax.y * (1 - pointscale)), studiobbox->bbmin.z + (studiobbox->bbmax.z * (1 - pointscale))),
		Vector(studiobbox->bbmax.x - (studiobbox->bbmax.x * (1 - pointscale) * .5f), studiobbox->bbmin.y + (studiobbox->bbmax.y * (1 - pointscale)), studiobbox->bbmin.z + (studiobbox->bbmax.z * (1 - pointscale))),
		Vector(studiobbox->bbmax.x - (studiobbox->bbmax.x * (1 - pointscale) * .5f), studiobbox->bbmax.y - (studiobbox->bbmax.y * (1 - pointscale)), studiobbox->bbmax.z - (studiobbox->bbmax.z * (1 - pointscale))),
		Vector(studiobbox->bbmin.x + (studiobbox->bbmax.x * (1 - pointscale) * .5f), studiobbox->bbmax.y - (studiobbox->bbmax.y * (1 - pointscale)), studiobbox->bbmax.z - (studiobbox->bbmax.z * (1 - pointscale))),
		Vector(studiobbox->bbmin.x + (studiobbox->bbmax.x * (1 - pointscale) * .5f), studiobbox->bbmin.y + (studiobbox->bbmax.y * (1 - pointscale)), studiobbox->bbmax.z - (studiobbox->bbmax.z * (1 - pointscale))),
		Vector(studiobbox->bbmax.x - (studiobbox->bbmax.x * (1 - pointscale) * .5f), studiobbox->bbmin.y + (studiobbox->bbmax.y * (1 - pointscale)), studiobbox->bbmax.z - (studiobbox->bbmax.z * (1 - pointscale))) };

	float flPitch = Entity->m_angEyeAngles( ).x;

	if( iHitbox == 12 )
	{
		if( g_CVars.Aimbot.HitboxMode == 0 )
		{
			if( g_CVars.Aimbot.AutoHeightMode[ Entity->entindex( ) ] == 1 )
			{
				if( Entity->m_vecVelocity( ).Length2D( ) < 40.f && !( Entity->m_fFlags( ) & FL_DUCKING ) )
				{
					Vector a = ( ( points[ 3 ] + points[ 5 ] ) * .5f );

					if( ( flPitch > 50.f ) && ( flPitch < 91.f ) )
					{
						Vector b = ( ( ( a - points[ 0 ] ) / 3 ) * 4 );
						Vector c = ( points[ 0 ] + ( b * .7f ) ); //( flPitch / 89.f ) ) );
						points[ 0 ] = c;
					}
					else if( ( flPitch >= -91.f ) && ( flPitch <= -50.f ) ) points[ 0 ].z -= 1.f;
				}
				else
				{
					if( ( flPitch > 50.f ) && ( flPitch < 91.f ) )
					{
						points[ 0 ].x = studiobbox->bbmin.x * .75f;
						points[ 0 ].y = studiobbox->bbmax.y * .75f; 
						points[ 0 ].z = ( studiobbox->bbmin.z + studiobbox->bbmax.z ) * .5f;
					}
					else if( ( flPitch >= -91.f ) && ( flPitch <= -50.f ) )
					{
						//points[ 0 ].x = studiobbox->bbmin.x * .75f;
						//points[ 0 ].y = studiobbox->bbmax.y * .75f;
						points[ 0 ].z -= 1.f;
					}
				}
			}
		}
		else
		{
			if( g_CVars.Aimbot.HitboxMode == 2 || g_CVars.Aimbot.HitboxMode == 3 )
			{		
				if( ( flPitch > 50.f ) && ( flPitch < 91.f ) )
				{
					points[ 0 ].x = studiobbox->bbmin.x * .75f;
					points[ 0 ].y = studiobbox->bbmax.y * .75f; 
					points[ 0 ].z = ( studiobbox->bbmin.z + studiobbox->bbmax.z ) * .5f;

					if( g_CVars.Aimbot.HitboxMode == 2 ) points[ 0 ] += Vector( 0, .9f, .5f );
				}
				else if( ( flPitch >= -91.f ) && ( flPitch <= -50.f ) )
				{
					//points[ 0 ].x = studiobbox->bbmin.x * .75f;
					//points[ 0 ].y = studiobbox->bbmax.y * .75f;
					points[ 0 ].z -= 1.f;
				}
			}
			else if( g_CVars.Aimbot.HitboxMode == 4 )
			{
				Vector a = ( ( points[ 3 ] + points[ 5 ] ) * .5f );

				if( ( flPitch > 50.f ) && ( flPitch < 91.f ) )
				{
					Vector b = ( ( ( a - points[ 0 ] ) / 3 ) * 4 );
					Vector c = ( points[ 0 ] + ( b * .7f ) ); //( flPitch / 89.f ) ) );
					points[ 0 ] = c;
				}
				else if( ( flPitch >= -91.f ) && ( flPitch <= -50.f ) ) points[ 0 ].z -= 1.f;
			}
		}
	}
	else points[ 0 ] += points[ 0 ] * .5f;

	for( int index = 0; index <= 8; ++index ) VectorTransform( points[ index ], matrix[ studiobbox->bone ], vecCorners[ index ] );
}

bool BoneFilter( int bone )
{
	if( bone > 18 && bone < 28 ) return false; 
	else if( bone > 31 && bone < 41 ) return false;
	else return true; 
}

bool Aimbot::GetBone( int iBone, BasePlayer* Target, Vector& vBonePos )
{
	static matrix3x4_t matrix[ 128 ];

	if( !Target->SetupBones( matrix, 128, 0x100, Target->m_flSimulationTime( ) ) ) return false;

	vBonePos.x = matrix[ iBone ][ 0 ][ 3 ];
	vBonePos.y = matrix[ iBone ][ 1 ][ 3 ];
	vBonePos.z = matrix[ iBone ][ 2 ][ 3 ];

	return true;
}

int GetPlayerModifiedDamage( const float &constdamage, bool isHeadshot, bool isFriendly, bool hasHelmet, CSWeapon* Weapon, BaseEntity *targetEntity )
{
	WeaponInfo WeaponInfo = g_NoSpread.GetWeaponInfo( Weapon );

	float damage = constdamage;
	if( isFriendly ) damage *= .35f;

	int armor = targetEntity->m_ArmorValue( );
	if( ( armor > 0 ) && ( !isHeadshot || ( isHeadshot && hasHelmet ) ) )
	{
		float weaponArmorRatio = ( .5f * WeaponInfo.ArmorRatio );

		float newdamage = ( weaponArmorRatio * damage );
		float armordamage = ( ( damage - newdamage ) * .5f );

		if( armordamage <= ( float )armor )
		{
			armordamage = floor( armordamage );
		}
		else
		{
			newdamage = ( damage + ( ( float )armor * -2.f ) );
			armordamage = ( int )armor;
		}

		damage = floor( newdamage );
	}
	else damage = floor( damage );
	return ( int )damage;
}

float GetHitgroupModifiedDamage( float dmg, int hitgroup )
{
	static float hitgroupModifiers[ ] = { 1.f, 4.f, 1.f, 1.25f, 1.f, 1.f, .75f, .75f };
	return( dmg * hitgroupModifiers[ hitgroup ] );
}

int Aimbot::GetTotalDamage( BaseEntity* LocalPlayer, CSWeapon* Weapon, BaseEntity** ppPlayerHit )
{
	if( !LocalPlayer ) return -1;

	trace_t traceData, wallTraceData;
	Ray_t ray;

	WeaponInfo WeaponInfo = g_NoSpread.GetWeaponInfo( Weapon );

	int currentPenetration = WeaponInfo.Penetration;
	float currentPenetrationPower = WeaponInfo.PenetrationPower;
	float currentDamage = ( float )WeaponInfo.Damage;
	float currentMaxRange = WeaponInfo.MaxRange;

	Vector start = EyePosition, wall;
	Vector end;
	float tracedDistance = 0.f;
	float multiplier = 24.f;
	BaseEntity *skipPlayer = 0;
	BaseEntity *tmp = 0;
	TraceFilterSkipTwoEntities TraceFilter( LocalPlayer, skipPlayer );
	int totalDamage = 0;
	float wallThickness;
	bool isGrate;
	int material;

	float penetrationPowerModifier = 1.f;
	float damageModifier = .99f;

	Vector clip;
	static ConVar* mp_friendlyfire = g_pCvar->FindVar( /*mp_friendlyfire*/XorStr<0x7A,16,0x24CED9A4>("\x17\x0B\x23\x1B\x0C\x16\xE5\xEF\xE6\xEF\xFD\xE3\xEF\xF5\xED"+0x24CED9A4).s );
	float tmpDistance;

	while( true )
	{
		end = ( start + ( vecDirection * currentMaxRange ) );
		ray.Init( start, end );
		g_pEngineTrace->TraceRay( ray, 0x4600400B, ( ITraceFilter* )&TraceFilter, &traceData );
		clip = ( end + ( vecDirection * 40.0f ) );
		g_Stuff.ClipTraceToPlayers( start, clip, 0x4600400B, &TraceFilter, &traceData );
		tmp = traceData.m_pEnt;

		if( tmp && tmp->entindex( ) > 0 && tmp->entindex( ) <= g_pGlobals->maxClients ) 
			skipPlayer = tmp;
		else 
			skipPlayer = 0;

		if( traceData.fraction == 1.f ) break;
		
		tmpDistance = ( tracedDistance + ( currentMaxRange * traceData.fraction ) );
		currentDamage *= pow( WeaponInfo.RangeModifier, ( tmpDistance * .002f ) );

		if( skipPlayer )
		{
			if( ( g_CVars.Aimbot.FriendlyFire && ( skipPlayer->m_iTeamNum( ) == LocalPlayer->m_iTeamNum( ) ) ) || ( skipPlayer->m_iTeamNum( ) != LocalPlayer->m_iTeamNum( ) ) )
			{
				totalDamage += GetPlayerModifiedDamage( GetHitgroupModifiedDamage( currentDamage, traceData.hitgroup ),
					( traceData.hitgroup == 1 ), 
					( skipPlayer->m_iTeamNum( ) == LocalPlayer->m_iTeamNum( ) ), 
					skipPlayer->m_bHasHelmet( ), 
					Weapon, 
					skipPlayer );

				if( ppPlayerHit && !*ppPlayerHit ) *ppPlayerHit = skipPlayer;
			}
		}

		isGrate = ( traceData.contents & CONTENTS_GRATE );
		material = ( int )g_pPhysicsSurfaceProps->GetSurfaceData( traceData.surface.surfaceProps )->game.material;

		if( !isGrate ) Weapon->GetMaterialParameters( material, penetrationPowerModifier, damageModifier );
		if( tmpDistance > WeaponInfo.PenetrationRange ) currentPenetration = ( currentPenetration <= 0 ) ? currentPenetration : 0;
		if( ( currentPenetration < 0 ) || ( ( currentPenetration == 0 ) && !isGrate ) ) break;

		while( true )
		{
			multiplier += 24.f;
			wall = ( traceData.endpos + ( vecDirection * multiplier ) );
			if( !( g_pEngineTrace->GetPointContents( ( traceData.endpos + ( vecDirection * multiplier ) ), 0 ) & 0x200400B ) ) break;
			if( multiplier > 128.f )
			{
				multiplier = -1.f;
				break;
			}
		}

		if( multiplier == -1.f ) break;

		ray.Init( wall, traceData.endpos );
		g_pEngineTrace->TraceRay( ray, 0x4600400B, 0, &wallTraceData );

		if( wallTraceData.m_pEnt && ( wallTraceData.m_pEnt != traceData.m_pEnt ) )
		{
			g_Stuff.UTIL_TraceLine( wall, traceData.endpos, 0x4600400B, wallTraceData.m_pEnt, 0, &wallTraceData );
		}

		wallThickness = ( wallTraceData.endpos - traceData.endpos ).Length( );

		if( ( material == ( int )g_pPhysicsSurfaceProps->GetSurfaceData( wallTraceData.surface.surfaceProps )->game.material ) && ( ( material == 'W' ) || ( material == 'M' ) ) ) penetrationPowerModifier += penetrationPowerModifier;
		if( wallThickness > ( currentPenetrationPower * penetrationPowerModifier ) ) break;

		currentPenetrationPower -= ( wallThickness / penetrationPowerModifier );
		tracedDistance = ( tmpDistance + wallThickness );
		start = wallTraceData.endpos;
		currentMaxRange = ( ( currentMaxRange - tracedDistance ) * .5f );
		currentDamage *= damageModifier;
		currentPenetration--;
	}

	if( totalDamage == 0 ) totalDamage = -1;
	return totalDamage;
}

void Aimbot::Reset( )
{
	Distance = INT_MAX;
	Temp = INT_MAX;
	TargetIndex = -1;
	vecDirection.Init( 0, 0, 0 );
	for( int i = 0; i <= 8; ++i ) vecCorners[ i ].Init( 0, 0, 0 );
	IsAimbotting = false;
	qFinalAngle = QAngle( 0, 0, 0 );
}

float GetDistance( Vector vOrigin )
{
	Vector vVec;
	VectorSubtract( vOrigin, g_Aimbot.vecDirection, vVec );
	return ( sqrt( vVec[ 0 ] * vVec[ 0 ] + vVec[ 1 ] * vVec[ 1 ] + vVec[ 2 ] * vVec[ 2 ] ) );
}

bool IsAimingAtMe( BasePlayer* LocalPlayer, BasePlayer* Target )
{    
	Vector resultLocal = EyePosition;
	Vector resultentity = Target->EyePosition( );	
	Vector m_vTraceVector = Vector( resultLocal - resultentity );
	
	if( !resultLocal.IsValid( ) || !resultentity.IsValid( ) || !m_vTraceVector.IsValid( ) ) return false;

    QAngle m_vAimAngles;
	VectorAngles( m_vTraceVector, m_vAimAngles );
    m_vAimAngles.x *= -1;

    if( !m_vAimAngles.IsValid( ) ) return false;

    double variationPitch = double( m_vAimAngles.x - Target->m_angEyeAngles( ).x );
    double variationYaw = double( m_vAimAngles.y - Target->m_angEyeAngles( ).y );

    while( variationPitch < 0 ) variationPitch += 360.0; 
    while( variationYaw < 0 ) variationYaw   += 360.0; 

    while( variationPitch > 180.0 ) variationPitch = 360.0 - variationPitch;
    while( variationYaw > 180.0 ) variationYaw   = 360.0 - variationYaw;

    return ( variationPitch <= 2 ) && ( variationYaw <= 3 );
}

void MakeVector( QAngle pfIn, Vector &pfOut )
{
	float pitch;
	float yaw;
	float tmp;		
	
	pitch = ( float ) ( pfIn[ 0 ] * M_PI / 180 );
	yaw = ( float ) ( pfIn[ 1 ] * M_PI / 180 );
	tmp = ( float ) cos( pitch );
	
	pfOut[ 0 ] = ( float ) ( -tmp * -cos( yaw ) );
	pfOut[ 1 ] = ( float ) ( sin( yaw )*tmp );
	pfOut[ 2 ] = ( float ) -sin( pitch );
}

void MakeVector( QAngle pfIn, QAngle &pfOut )
{
	float pitch;
	float yaw;
	float tmp;		
	
	pitch = ( float ) ( pfIn[ 0 ] * M_PI / 180 );
	yaw = ( float ) ( pfIn[ 1 ] * M_PI / 180 );
	tmp = ( float ) cos( pitch );
	
	pfOut[ 0 ] = ( float ) ( -tmp * -cos( yaw ) );
	pfOut[ 1 ] = ( float ) ( sin( yaw )*tmp );
	pfOut[ 2 ] = ( float ) -sin( pitch );
}

float AngleDifference( QAngle angle, Vector src, Vector dst )
{ 
	QAngle ang;
	Vector aim;
	float difference; 

	g_Stuff.CalculateAngles( src, dst, ang ); 
	MakeVector( angle, aim ); 
	MakeVector( ang, ang );      

	float mag_s = sqrt( ( aim[ 0 ] * aim[ 0 ] ) + ( aim[ 1 ] * aim[ 1 ] ) + ( aim[ 2 ] * aim[ 2 ] ) ); 
	float mag_d = sqrt( ( aim[ 0 ] * aim[ 0 ] ) + ( aim[ 1 ] * aim[ 1 ] ) + ( aim[ 2 ] * aim[ 2 ] ) ); 

	float u_dot_v = aim[ 0 ] * ang[ 0 ] + aim[ 1 ] * ang[ 1]  + aim[ 2 ] * ang[ 2 ]; 

	difference = acos( u_dot_v / ( mag_s * mag_d ) ) * ( 180.0f / M_PI ); 

	return difference; 
}

int next_shot;
int Rate( BasePlayer* LocalPlayer, BasePlayer* Ent )
{
	int rate = 0;

	if( g_CVars.Aimbot.TargetSelection == 0 ) rate = LocalPlayer->GetAbsOrigin( ).DistTo( Ent->GetAbsOrigin( ) ); // distance
	if( g_CVars.Aimbot.TargetSelection == 1 ) rate = Ent->m_iHealth( ); // health
	if( g_CVars.Aimbot.TargetSelection == 2 || g_CVars.Aimbot.TargetSelection == 3 ) rate = Ent->entindex( ) > next_shot ? 0 : 1; // next shot

	return rate;
}

void Aimbot::Main( CUserCmd* pCmd, BasePlayer* LocalPlayer )
{
	CSWeapon* Weapon = ( CSWeapon* ) LocalPlayer->GetActiveBaseCombatWeapon( );
	if( !Weapon || !Weapon->IsWeapon( ) ) return;

	WeaponInfo wpnInfo = g_NoSpread.GetWeaponInfo( Weapon );

	Reset( );

	static int iSpot;

	int m_iWeaponID = Weapon->GetWeaponID( );

	if( Weapon->GetWeaponID( ) == 17 )
	{
		if( g_CVars.Aimbot.BodyAWP ) iSpot = HITBOX_STOMACH;
		else iSpot = g_CVars.Aimbot.Hitbox;
	}
	else iSpot = g_CVars.Aimbot.Hitbox;

	static int Hitboxes[] = { iSpot, HITBOX_NECK, HITBOX_CHEST, HITBOX_STOMACH, HITBOX_R_TOE0, HITBOX_L_UPPERARM, HITBOX_R_UPPERARM, HITBOX_L_THIGH, HITBOX_R_THIGH, HITBOX_L_HAND, HITBOX_R_HAND, HITBOX_L_FOOT, HITBOX_R_FOOT, HITBOX_L_FOREARM, HITBOX_R_FOREARM, HITBOX_L_CALF, HITBOX_R_CALF, HITBOX_PELVIS };

	if( g_CVars.Aimbot.Key > 0 )
	{
		if( !GetAsyncKeyState( g_CVars.Aimbot.Key ) ) return;
	}

	for (auto i = g_pGlobals->maxClients; i >= 1; --i)
	{
		if (i == g_pEngineClient->GetLocalPlayer()) continue;
		BasePlayer* Ent = (BasePlayer*)g_pClientEntityList->GetClientEntity(i);
		if (Ent == 0) continue;
		if (Ent->IsDormant()) continue;
		if (Ent->m_lifeState() != 0)
		{
			g_Resolver.shotsfired[i] = 0;
			g_Resolver.shotsfired_old[i] = 0;
			continue;
		}

		if (!g_CVars.Aimbot.FriendlyFire)
		{
			if (Ent->m_iTeamNum() == LocalPlayer->m_iTeamNum()) continue;
		}

		if (Ent->m_iHealth() > 500) continue;
		if (Ent->IsSpawnProtectedPlayer()) continue;
		if (g_CVars.PlayerList.Friend[i]) continue;
		if (Ent->m_vecOrigin().DistTo(EyePosition) > wpnInfo.MaxRange) continue;

		if (g_Whitelist.List(i)) iSpot = HITBOX_HEAD;

		int best_record = g_LagCompensation.GetBestRecord(LocalPlayer, Weapon, Ent);
		g_LagCompensation.bestrecord[i] = best_record;

		CTickRecord* backup = &pBackupData[i];
		CTickRecord* current = &pPlayerHistory[i][best_record];
		CTickRecord* previous = &pPlayerHistory[i][best_record + 1];
		CTickRecord simulation = pSimulationData[i];

		if (g_CVars.Aimbot.Interpolation.LagPrediction && g_LagCompensation.CheckDelta(current) && !g_Whitelist.List(i))
		{
			g_BoneCacheHelper.BackupCache(Ent);
			g_Stuff.StoreTickRecord(Ent, backup);

			float currentdirection = RAD2DEG(atan2(current->m_Velocity.x, current->m_Velocity.y));
			float previousdirection = RAD2DEG(atan2(previous->m_Velocity.x, previous->m_Velocity.y));
			float directiondelta = currentdirection - previousdirection;
			float directionvalue = directiondelta / (current->m_SimulationTime - previous->m_SimulationTime);

			int simulationticks = clamp((TIME_TO_TICKS(current->m_SimulationTime - previous->m_SimulationTime) + TIME_TO_TICKS(g_pEngineClient->GetNetChannelInfo()->GetPing())), 1, 15);

			if (g_CVars.Aimbot.Interpolation.LagPrediction == 2 && (current->m_Origin - previous->m_Origin).LengthSqr() > 4096.f)
			{
				if (!current->m_Simulated)
				{
					for (int cmd = 0; cmd < simulationticks; cmd++)
					{
						auto v50 = currentdirection + (directionvalue * g_pGlobals->interval_per_tick);
						simulation.m_Velocity.x = cos(DEG2RAD(v50)) * current->m_Velocity.Length2D();
						simulation.m_Velocity.y = sin(DEG2RAD(v50)) * current->m_Velocity.Length2D();
						g_Stuff.SimulatePlayerMovement(Ent, &simulation, !(Ent->m_fFlags() & FL_ONGROUND));
						simulation.m_SimulationTime += g_pGlobals->interval_per_tick;
						if (cmd == (simulationticks - 1)) simulation.m_Simulated = true;
					}
				}

				g_BoneCacheHelper.OverrideCache(Ent, &simulation);
			}
			else g_BoneCacheHelper.OverrideCache(Ent, current);

			int m_iAccumulatedBoneMask = *(int*)((DWORD)Ent + 0x49C + 0x4);
			int m_nReadableBones = *(int*)((DWORD)Ent + 0x4A8 + 0x4);
			int m_nWritableBones = *(int*)((DWORD)Ent + 0x4AC + 0x4);
			int m_iPrevBoneMask = *(int*)((DWORD)Ent + 0x498 + 0x4);

			*(int*)((DWORD)Ent + 0x4A8 + 0x4) = 0;							// baseanimating + 0x4A8
			*(int*)((DWORD)Ent + 0x4AC + 0x4) = 0;							// baseanimating + 0x4AC
			*(int*)((DWORD)Ent + 0x498 + 0x4) = m_iAccumulatedBoneMask;		// baseanimating + 0x498
			*(int*)((DWORD)Ent + 0x49C + 0x4) = 0;							// baseanimating + 0x49C
		}

		int rate = Rate(LocalPlayer, Ent);
		if (rate > Temp) continue;

		if (Weapon->GetWeaponID() == 17) // awp
		{
			GetHitbox(iSpot, Ent);

			if (CheckVisible(EyePosition, vecCorners[0], Ent, LocalPlayer))
			{
				VectorSubtract(vecCorners[0], EyePosition, vecDirection);
				VectorNormalizeFast(vecDirection);

				if (g_Stuff.IsReadyToShoot(LocalPlayer, Weapon))
				{
					VectorAngles(vecDirection, pCmd->viewangles);
					IsAimbotting = true;
				}

				TargetIndex = i;
				Temp = rate;
			}
		}
		else
		{
			int size = (g_CVars.Aimbot.HitScan == 0) ? 0 : ((g_CVars.Aimbot.HitScan == 1) ? 4 : ((g_CVars.Aimbot.HitScan == 2) ? 8 : 17));
			for (int m_iHitbox = size; m_iHitbox >= 0; m_iHitbox--)
			{
				int hitbox = (g_CVars.Aimbot.HitScan == 0) ? iSpot : Hitboxes[m_iHitbox];
				GetHitbox(hitbox, Ent);

				if ((g_CVars.Aimbot.MultiSpot == 1 && hitbox == iSpot) || g_CVars.Aimbot.MultiSpot == 2)
				{
					for (int m_iCorners = 8; m_iCorners > 0; m_iCorners--)
					{
						VectorSubtract(vecCorners[m_iCorners], EyePosition, vecDirection);
						VectorNormalizeFast(vecDirection);

						if (CheckVisibleAWallCheck(EyePosition, vecCorners[m_iCorners], Ent, LocalPlayer))
						{
							if (g_Stuff.IsReadyToShoot(LocalPlayer, Weapon))
							{
								VectorAngles(vecDirection, pCmd->viewangles);
								IsAimbotting = true;
							}

							TargetIndex = i;
							Temp = rate;
						}
					}
				}

				VectorSubtract(vecCorners[0], EyePosition, vecDirection);
				VectorNormalizeFast(vecDirection);

				if (CheckVisibleAWallCheck(EyePosition, vecCorners[0], Ent, LocalPlayer))
				{
					if (g_Stuff.IsReadyToShoot(LocalPlayer, Weapon))
					{
						VectorAngles(vecDirection, pCmd->viewangles);
						IsAimbotting = true;
					}

					TargetIndex = i;
					Temp = rate;
				}
			}
		}

		vecLagComp[i] = vecCorners[0];

		if (g_CVars.Aimbot.Interpolation.LagPrediction && g_LagCompensation.CheckDelta(current) && !g_Whitelist.List(i))
		{
			g_BoneCacheHelper.RestoreCache(Ent);
			g_Stuff.ApplyTickRecord(Ent, backup); //g_LagCompensation.RestoreBackup( Entity );
		}
	}

	if (IsAimbotting && TargetIndex != -1)
	{
		if (g_CVars.Aimbot.AutoShoot)
		{
			CTickRecord simulation = pSimulationData[TargetIndex];
			if (g_CVars.Aimbot.Interpolation.LagPrediction == 2 && simulation.m_Simulated ) pCmd->buttons |= IN_ATTACK;
			else pCmd->buttons |= IN_ATTACK;
		}
		if (g_CVars.Aimbot.TargetSelection != 3) next_shot = TargetIndex;
	}
	else if (Weapon->ShouldReload()) pCmd->buttons |= IN_RELOAD;

	if( g_CVars.Aimbot.TargetSelection == 3 ) next_shot = TargetIndex;
	if( !g_CVars.Aimbot.Silent ) g_pEngineClient->SetViewAngles( pCmd->viewangles );
}