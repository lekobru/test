#ifndef __LAGCOMPENSATION_H__
#define __LAGCOMPENSATION_H__

enum InvalidatePhysicsBits_t
{
	POSITION_CHANGED	= 0x1,
	ANGLES_CHANGED		= 0x2,
	VELOCITY_CHANGED	= 0x4,
	ANIMATION_CHANGED	= 0x8,
};

class CTickRecord
{
public:
	CTickRecord( ){
		Reset( );
	}

	~CTickRecord( ) {
		Reset( );
	}

	CTickRecord& operator = ( CTickRecord &v )
	{
		m_Simulated = v.m_Simulated;

		m_Origin = v.m_Origin;
		m_Velocity = v.m_Velocity;
		m_Mins = v.m_Mins;
		m_Maxs = v.m_Maxs;

		m_EyeAngles = v.m_EyeAngles;

		m_SimulationTime = v.m_SimulationTime;
		m_Cycle = v.m_Cycle;

		for (int i = 0; i < 128; i++) m_BoneCache[i] = v.m_BoneCache[i];

		for( int i = 0; i < 24; i++ ) m_PoseParameter[ i ] = v.m_PoseParameter[ i ];
		for( int i = 0; i < 4; i++ ) m_EncodedController[ i ] = v.m_EncodedController[ i ];
		for( int i = 0; i < 64; i++ ) m_flexWeight[ i ] = v.m_flexWeight[ i ];
		for( int i = 0; i < 15; i++ ) m_AnimationLayer[ i ] = v.m_AnimationLayer[ i ];

		m_Sequence = v.m_Sequence;
		m_Flags = v.m_Flags;
		return *this;
	}

	void Reset( )
	{
		m_Simulated = false;

		m_Origin = Vector( 0, 0, 0 );
		m_Velocity = Vector( 0, 0, 0 );
		m_Mins = Vector( 0, 0, 0 );
		m_Maxs = Vector( 0, 0, 0 );

		m_EyeAngles = QAngle( 0, 0, 0 );

		m_SimulationTime = 0.f;
		m_Cycle = 0.f;

		for (int i = 0; i < 128; i++) m_BoneCache[i] = matrix3x4_t();

		for( int i = 0; i < 24; i++ ) m_PoseParameter[ i ] = 0.f;
		for( int i = 0; i < 4; i++ ) m_EncodedController[ i ] = 0.f;
		for( int i = 0; i < 64; i++ ) m_flexWeight[ i ] = 0.f;
		for( int i = 0; i < 15; i++ ) m_AnimationLayer[ i ] = C_AnimationLayer( );

		m_Sequence = 0;
		m_Flags = 0;
	}

	bool m_Simulated;
	Vector m_Origin, m_Velocity, m_Mins, m_Maxs;
	float m_SimulationTime, m_Cycle;
	int m_Sequence, m_Flags;
	QAngle m_EyeAngles;
	matrix3x4_t m_BoneCache[128];
	float m_PoseParameter[ 24 ], m_EncodedController[ 4 ], m_flexWeight[ 64 ];
	C_AnimationLayer m_AnimationLayer[ 15 ];
};

class Resolver
{
public:
	int shotsfired[ 64 ], shotsfired_old[ 64 ], angleindex[ 64 ][3];
	float angle[64][3], angle_old[64][3];
	float flResAngle[64];
	float SelectAngle( BasePlayer*, int );
	bool ShouldLogShots[64];
	void Think( BasePlayer* );
};
extern Resolver g_Resolver;

class LagCompensation
{
public:
	CTickRecord HistoryData[ 64 ][ 32 ];
	CTickRecord SimulationData[ 64 ];
	CTickRecord BackupData[ 64 ];

	void Store( );
	void Restore( BasePlayer* );
	void RestoreBackup( BasePlayer* );
	bool ShouldRestoreBackup[ 64 ];
	float LerpTime();
	int ServerTick();
	int GetBestRecord(BasePlayer*, CSWeapon*, BasePlayer*);
	int bestrecord[64];
	bool CheckDelta(CTickRecord*);
};
extern LagCompensation g_LagCompensation;

#endif //__LAGCOMPENSATION_H__