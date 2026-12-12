#include "SNWorld.h"
#include "SNSystemConfig.h"
#include "SNWGlobalObject.h"
#include "SNMath.h"
#include "SNWindowsAPI.h"

SNWorldPos SNWorld::CurrentPos = {0};
SNWMeshManager SNWorld::MeshManager;
SNWGlobalObject SNWorld::GlobalObject;
UInt32 SNWorld::WorldCount = 0; 
UInt32 SNWorld::WorldTime = 0;

SNSoftTimer SNWorld::GroundAnimeTimer;
Int32 SNWorld::GroundAnimeStep;

Boolean SNWorld::GroundEffectUpdateMode = false;

Boolean SNWorld::Run = false;
Boolean SNWorld::Suspend = false;
SNWNearbySpace SNWorld::NearbySpace;	// 周辺空間

Int32 SNWorld::WorldTimeAcc = 1;
Int32 SNWorld::TimeMin;
Int32 SNWorld::TimeHour;
Int32 SNWorld::TimeDay;
SNWorldDir SNWorld::GlobalLight;

SNWActObject SNWorld::PCObject;

SNWPhysics SNWorld::Physics;

SNWorkerThread SNWorld::Worker[WorkerThreadNum];
Int64 SNWorld::WorkerInfo[WorkerThreadNum + 1][WorkerInfoNum];


// 初期化
Void SNWorld::Initialize()
{
	Int32 cnt;
	Int32 cnt2;

	CurrentPos = {0};
	WorldCount = 0;
	WorldTime = 0;
	Run = false;
	Suspend = false;

	TimeHour = 0;
	GlobalLight = TimeToGlobalLight[TimeHour];

	MeshManager.Initialize();
	NearbySpace.Initialize();

	GlobalObject.Initialize();
	GlobalObject.Load();

	// PCオブジェクトの設定
	PCObject.SetObject(GlobalObject.RefObject(SNWGlobalObjectPlayer));

	GroundAnimeTimer.Initialize();
	GroundAnimeStep = 0;

	// 物理エンジンの初期化
	Physics.Initialize();

	// 物理エンジン設定
	Physics.SetSpace(&NearbySpace);
	Physics.SetGlobalObject(&GlobalObject);

	for (cnt = 0; cnt < WorkerThreadNum + 1; cnt++)
	{
		for (cnt2 = 0; cnt2 < WorkerInfoNum; cnt2++)
		{
			WorkerInfo[cnt][cnt2] = 0;
		}
	}

	return;
}

// 終了
Void SNWorld::Terminate()
{
	NearbySpace.Terminate();
	MeshManager.Terminate();

	GlobalObject.Save();
	GlobalObject.Terminate();

	// 物理エンジン終了
	Physics.Terminate();

	return;
}

Void SNWorld::Start()
{
	Run = true;
	Suspend = false;
	GroundAnimeTimer.Start(SNSystemConfig::GroundAnimeInterval);
	return;
}

Void SNWorld::End()
{
	Run = false;
	GroundAnimeTimer.Stop();
	return;
}

Void SNWorld::Pause()
{
	Suspend = true;
	GroundAnimeTimer.Stop();

	return;
}

// 更新
Void SNWorld::Update()
{
	if (Run && !Suspend)
	{
		// 更新準備
		WorldCount++;
		NearbySpace.UpdateStart(&CurrentPos, WorldCount);

		UpdateWorldTime();

		// 地形アニメカウンタ制御
		if (GroundAnimeTimer.IsTimeout())
		{
			GroundAnimeTimer.Restart();
			GroundAnimeStep = (Int32)SNMath::Increment(GroundAnimeStep, 0, SNMapchip::MapchipAnimeStep - 1);
		}

		// 地形更新
		MeshManager.Update(&CurrentPos);

		// グローバルオブジェクト更新
		GlobalObject.Update();

		// 地形オブジェクト登録
		MeshManager.RegisterNearbyObject(&NearbySpace);

		// グローバルオブジェクト登録
		GlobalObject.RegisterNearbyObject(&NearbySpace);

		// 物理エンジン実行
		Physics.Update();

		// 地形エフェクト登録
		RegisterGroundEffect();

		// グローバルオブジェクトの影登録
		GlobalObject.RegisterShadow(&NearbySpace);

		// 距離更新
		NearbySpace.UpdateObjectDist2();
	}
	// サスペンド中
	else if (Run && Suspend)
	{
		// 更新準備
		WorldCount++;
		NearbySpace.UpdateStart(&CurrentPos, WorldCount);

		// 地形アニメカウンタ制御
		if (GroundAnimeTimer.IsTimeout())
		{
			GroundAnimeTimer.Restart();
			GroundAnimeStep = (Int32)SNMath::Increment(GroundAnimeStep, 0, SNMapchip::MapchipAnimeStep - 1);
		}

		// サスペンド時は地形以外の更新はせず登録だけにする

		// 地形更新
		MeshManager.Update(&CurrentPos);

		// 地形オブジェクト登録
		MeshManager.RegisterNearbyObject(&NearbySpace);

		// グローバルオブジェクト登録
		GlobalObject.RegisterNearbyObject(&NearbySpace);

		// 地形エフェクト登録
		RegisterGroundEffect();

		// グローバルオブジェクトの影登録
		GlobalObject.RegisterShadow(&NearbySpace);
	}

	return;
}

Boolean SNWorld::IsReady()
{
	Boolean ret = false;

	ret = MeshManager.IsIdle();

	return ret;
}

Boolean SNWorld::IsSuspend()
{
	return Suspend;
}


// PC取得
SNWActObject* SNWorld::GetPCObject()
{
	return &PCObject;
}

// カレント座標設定
Void SNWorld::SetCurrentPos(SNWorldPos* pos)
{
	CurrentPos = *pos;

	return;
}

SNWorldPos* SNWorld::GetCurrentPos()
{
	return &CurrentPos;
}

// カレント座標移動
Void SNWorld::MoveCurrentPos(SNWorldPos* pos)
{
	CurrentPos.X += pos->X;
	CurrentPos.Y += pos->Y;
	CurrentPos.Z += pos->Z;

	return;
}

// 地形書き込み
Void SNWorld::WriteGroundData(SNWorldPos* pos, SNMapchip::SNMapchipCode code)
{
	MeshManager.Write(pos, code);

	return;
}

Void SNWorld::FlushGroundData()
{
	MeshManager.RunWrite();

	return;
}

SNWNearbySpace* SNWorld::GetNearbySpace()
{
	return &NearbySpace;
}

SNWGlobalObject* SNWorld::GetGlobalObject()
{
	return &GlobalObject;
}

Int32 SNWorld::GetAGroundAnimeStep()
{
	return GroundAnimeStep;
}

SNWTimeZone SNWorld::GetTimeZone()
{
	return TimeToTimeZone[TimeHour];
}

Int8 SNWorld::DirToAngle(SNWorldDir dir)
{
	return DirToAngleTable[dir];
}

Void SNWorld::SetGroundEffectUpdateMode(Boolean update)
{
	GroundEffectUpdateMode = update;

	return;
}

SNWorldDir SNWorld::GetGlobalLight()
{
	return GlobalLight;
}

// ワールドタイム取得
Void SNWorld::GetWorldTime(Int32* min, Int32* hour, Int32* day)
{
	*min = TimeMin;
	*hour = TimeHour;
	*day = TimeDay;

	return;
}

// ワールドタイム設定
Void SNWorld::SetWorldTime(Int32 min, Int32 hour, Int32 day)
{
	TimeMin = min;
	TimeHour = hour;
	TimeDay = day;

	return;
}

Void SNWorld::SetWorldTimeAcc(Int32 acc)
{
	WorldTimeAcc = acc;

	return;
}

SNWPhysics* SNWorld::RefPhysics()
{
	return &Physics;
}

Void SNWorld::RegisterGroundEffect()
{
	UInt32 obj_num = (UInt32)NearbySpace.GetObjectNum();
	UInt32 cnt;
	UInt32 start_step = (obj_num / ParallelProcNum) + (Int64)((obj_num % ParallelProcNum) != 0);
	UInt32 start = 0;
	Boolean run = true;
	static Int32 effect_update_cnt = 0;

	effect_update_cnt++;

	if (GroundEffectUpdateMode && (SNSystemConfig::FPS <= effect_update_cnt))
	{
		effect_update_cnt = 0;

		// エフェクト更新開始
		// 更新中は地形データをロックする
		// ロックできない場合、更新処理を行わない
		//
		// マルチスレッド処理だが同一ブロックへの更新はしないので
		// メインスレッドでのロックのみを行う

		MeshManager.BeginUpdateEffect();

		for (cnt = 0; cnt < WorkerThreadNum; cnt++)
		{
			// ワーカー用の情報セット
			WorkerInfo[cnt][0] = start;
			WorkerInfo[cnt][1] = SNMath::SelectMin(obj_num, start_step);
			obj_num -= start_step;
			start += start_step;

			// 実行関数を登録/実行
			Worker[cnt].ID = cnt;
			Worker[cnt].WorkerFunc = RegisterGroundEffectImp;
			Worker[cnt].IsComplete = false;
			Worker[cnt].Run();

			// ワーカーをリセットする
			Worker[cnt].Reset = true;
		}

		WorkerInfo[cnt][0] = start;
		WorkerInfo[cnt][1] = SNMath::SelectMin(obj_num, start_step);

		// 自分もワーカー処理
		RegisterGroundEffectImp(cnt, nullptr);

		// ワーカースレッドすべてが完了するまで待つ
		while (run)
		{
			Sleep(0);

			run = false;
			for (cnt = 0; cnt < WorkerThreadNum; cnt++)
			{
				run |= (!Worker[cnt].IsComplete);
			}
		}

		// エフェクト更新終了
		MeshManager.EndUpdateEffect();
	}

	return;
}

// 周辺空間へのエフェクト登録
Void SNWorld::RegisterGroundEffectImp(UInt32 id, Void* param)
{
	SNWNearbyObject* obj_ptr = nullptr;
	Int64 cnt;

	// 登録されたオブジェクトを走査

	for (cnt = WorkerInfo[id][0]; cnt < WorkerInfo[id][0] + WorkerInfo[id][1]; cnt++)
	{
		obj_ptr = NearbySpace.RefObject((Int32)cnt);

		// 対象オブジェクトが対象範囲内？
		if ((SNSystemConfig::GroundEffectOutRangeH < obj_ptr->Pos.X) &&
			(obj_ptr->Pos.X < SNWNearbySpaceSizeX - SNSystemConfig::GroundEffectOutRangeH) &&
			(SNSystemConfig::GroundEffectOutRangeH < obj_ptr->Pos.Y) &&
			(obj_ptr->Pos.Y < SNWNearbySpaceSizeY - SNSystemConfig::GroundEffectOutRangeH) &&
			(SNSystemConfig::GroundEffectOutRangeV < obj_ptr->Pos.Z) &&
			(obj_ptr->Pos.Z < SNWNearbySpaceSizeZ - SNSystemConfig::GroundEffectOutRangeV) &&
			(SNMapchip::Data[(Int32)(intptr_t)obj_ptr->UserData].Shadow))
		{
			switch (obj_ptr->Type)
			{
			case SNWNearbyObjectTypeGround:
				RegisterNearbyEffectGround(id, obj_ptr);
				break;
			}
		}
	}

	return;
}



Void SNWorld::RegisterNearbyEffectGround(UInt32 id, SNWNearbyObject* obj_ptr)
{
	Int32 x, y, z;
	UInt64 effect_flg = 0;
	Boolean exist_u;
	Boolean exist_r;
	Boolean exist_b;
	Boolean exist_l;
	Boolean exist_top;

	Boolean exist_uu;
	Boolean exist_ru;
	Boolean exist_bu;
	Boolean exist_lu;

	Boolean exist_bottom;

	Boolean ps_lt;
	Boolean ps_lb;
	Boolean ps_rt;
	Boolean ps_rb;

	Boolean lt_top = false;
	Boolean lt_left = false;
	Boolean lt_right = false;

	SNWorldPos glb_pos;


	static UInt64 gshadow[SNWorldDirNum] =
	{
		SNWNearbyEffectGroundBitGShadowLHigh | SNWNearbyEffectGroundBitGShadowRMid,	// top
		SNWNearbyEffectGroundBitGShadowLHigh | SNWNearbyEffectGroundBitGShadowRMid,	// N
		SNWNearbyEffectGroundBitGShadowLHigh | SNWNearbyEffectGroundBitGShadowRLow,	// NE
		SNWNearbyEffectGroundBitGShadowLMid  | SNWNearbyEffectGroundBitGShadowRLow,	// E
		SNWNearbyEffectGroundBitGShadowLLow | SNWNearbyEffectGroundBitGShadowRLow,	// SE
		SNWNearbyEffectGroundBitGShadowLLow | SNWNearbyEffectGroundBitGShadowRMid,	// S
		SNWNearbyEffectGroundBitGShadowLLow | SNWNearbyEffectGroundBitGShadowRHigh,	// SW
		SNWNearbyEffectGroundBitGShadowLMid | SNWNearbyEffectGroundBitGShadowRHigh,	// W
		SNWNearbyEffectGroundBitGShadowLHigh | SNWNearbyEffectGroundBitGShadowRHigh,// NW
	};

	x = (Int32)obj_ptr->Pos.X;
	y = (Int32)obj_ptr->Pos.Y;
	z = (Int32)obj_ptr->Pos.Z;

	// 周囲4つが地形？
	exist_u = NearbySpace.IsShadowBlocked(x, y - 1, z);
	exist_r = NearbySpace.IsShadowBlocked(x + 1, y, z);
	exist_b = NearbySpace.IsShadowBlocked(x, y + 1, z);
	exist_l = NearbySpace.IsShadowBlocked(x - 1, y, z);

	exist_top = NearbySpace.IsShadowBlocked(x, y, z + 1);

	exist_uu = NearbySpace.IsShadowBlocked(x, y - 1, z + 1);
	exist_ru = NearbySpace.IsShadowBlocked(x + 1, y, z + 1);
	exist_bu = NearbySpace.IsShadowBlocked(x, y + 1, z + 1);
	exist_lu = NearbySpace.IsShadowBlocked(x - 1, y, z + 1);

	exist_bottom = NearbySpace.IsShadowBlocked(x, y, z - 1);

	// 周囲に地形以外のセルがある
	if (!(exist_u && exist_r && exist_b && exist_l))
	{
		// ベースの影設定
		effect_flg |= SNWNearbyEffectGroundBitGShadowBase;

		// グローバル光源の反映
		effect_flg |= gshadow[GlobalLight];

		if (!exist_top)
		{
			// ボーダーの設定 周りがないとき
			effect_flg |= (exist_u ? 0 : SNWNearbyEffectGroundBitBorderU);
			effect_flg |= (exist_r ? 0 : SNWNearbyEffectGroundBitBorderR);
			effect_flg |= (exist_b ? 0 : SNWNearbyEffectGroundBitBorderB);
			effect_flg |= (exist_l ? 0 : SNWNearbyEffectGroundBitBorderL);
				}
	}

	// 側面、下面のボーダー設定
	effect_flg |= ((exist_r || exist_u) ? 0 : SNWNearbyEffectGroundBitBorderSideR);
	effect_flg |= ((exist_l || exist_b) ? 0 : SNWNearbyEffectGroundBitBorderSideL);
	effect_flg |= (exist_bottom ? 0 : SNWNearbyEffectGroundBitBorderBottom);


	// 周囲と上に地形以外のセルがある
	if (!(exist_u && exist_r && exist_b && exist_l && exist_top))
	{
		ps_lt = false;
		ps_rt = false;
		ps_lb = false;
		ps_rb = false;

		// 影を作る地形があるか調べる
		if (JudgeGroundPShadow(x, y, z, &ps_lt, &ps_rt, &ps_lb, &ps_rb))
		{
			// 投影情報をセット
			effect_flg |= (exist_b || (GlobalLight != SNWorldDirS) ? 0 : SNWNearbyEffectGroundBitGShadowLHigh);
			effect_flg |= (exist_b || (GlobalLight != SNWorldDirSE) ? 0 : SNWNearbyEffectGroundBitGShadowLHigh);
			effect_flg |= (exist_b || (GlobalLight != SNWorldDirSW) ? 0 : SNWNearbyEffectGroundBitGShadowLHigh);

			effect_flg |= (exist_r || (GlobalLight != SNWorldDirE) ? 0 : SNWNearbyEffectGroundBitGShadowRHigh);
			effect_flg |= (exist_r || (GlobalLight != SNWorldDirNE) ? 0 : SNWNearbyEffectGroundBitGShadowRHigh);
			effect_flg |= (exist_r || (GlobalLight != SNWorldDirSE) ? 0 : SNWNearbyEffectGroundBitGShadowRHigh);

			effect_flg |= (exist_top ? 0 : SNWNearbyEffectGroundBitPShadowT);
		}

		else
		{
			if (ps_lt)
			{
				effect_flg |= (exist_l || (GlobalLight != SNWorldDirNW) ? 0 : SNWNearbyEffectGroundBitGShadowLHigh);
				effect_flg |= (exist_l || (GlobalLight != SNWorldDirSW) ? 0 : SNWNearbyEffectGroundBitGShadowLHigh);

				effect_flg |= (exist_top ? 0 : SNWNearbyEffectGroundBitPShadowTUL);
				effect_flg |= (exist_top ? 0 : SNWNearbyEffectGroundBitPShadowTUR);
			}
			if (ps_rt)
			{

				effect_flg |= (exist_r || (GlobalLight != SNWorldDirNE) ? 0 : SNWNearbyEffectGroundBitGShadowRHigh);
				effect_flg |= (exist_r || (GlobalLight != SNWorldDirSE) ? 0 : SNWNearbyEffectGroundBitGShadowRHigh);

				effect_flg |= (exist_top ? 0 : SNWNearbyEffectGroundBitPShadowTUR);
				effect_flg |= (exist_top ? 0 : SNWNearbyEffectGroundBitPShadowTBR);
			}
			if (ps_lb)
			{
				effect_flg |= (exist_l || (GlobalLight != SNWorldDirNW) ? 0 : SNWNearbyEffectGroundBitGShadowLHigh);
				effect_flg |= (exist_l || (GlobalLight != SNWorldDirSW) ? 0 : SNWNearbyEffectGroundBitGShadowLHigh);

				effect_flg |= (exist_top ? 0 : SNWNearbyEffectGroundBitPShadowTBL);
				effect_flg |= (exist_top ? 0 : SNWNearbyEffectGroundBitPShadowTUL);
			}
			if (ps_rb)
			{
				effect_flg |= (exist_r || (GlobalLight != SNWorldDirNE) ? 0 : SNWNearbyEffectGroundBitGShadowRHigh);
				effect_flg |= (exist_r || (GlobalLight != SNWorldDirSE) ? 0 : SNWNearbyEffectGroundBitGShadowRHigh);

				effect_flg |= (exist_top ? 0 : SNWNearbyEffectGroundBitPShadowTBR);
				effect_flg |= (exist_top ? 0 : SNWNearbyEffectGroundBitPShadowTBL);
			}
		}
	}

	// 光源チェック
	JudgeGroundLight(x, y, z, &lt_top, &lt_left, &lt_right);

	if (lt_top)
	{
		effect_flg &= 
					~(SNWNearbyEffectGroundBitPShadowT |
					 SNWNearbyEffectGroundBitPShadowTUR |
					 SNWNearbyEffectGroundBitPShadowTBR |
					 SNWNearbyEffectGroundBitPShadowTBL |
					 SNWNearbyEffectGroundBitPShadowTUL);
	}

	if (lt_left)
	{
		effect_flg &=
			~(SNWNearbyEffectGroundBitGShadowLLow |
			SNWNearbyEffectGroundBitGShadowLMid |
			SNWNearbyEffectGroundBitGShadowLHigh);
	}

	if (lt_right)
	{
		effect_flg &=
			~(SNWNearbyEffectGroundBitGShadowRLow |
			SNWNearbyEffectGroundBitGShadowRMid |
			SNWNearbyEffectGroundBitGShadowRHigh);
	}
	

	// 周辺空間へエフェクト登録
	if (NearbySpace.RegisterGroundEffectToSpace(obj_ptr, GlobalLight, effect_flg))
	{
		glb_pos.X = obj_ptr->Pos.X + NearbySpace.GetBasePos()->X;
		glb_pos.Y = obj_ptr->Pos.Y + NearbySpace.GetBasePos()->Y;
		glb_pos.Z = obj_ptr->Pos.Z + NearbySpace.GetBasePos()->Z;

		MeshManager.SetEffect(&glb_pos, GlobalLight, effect_flg);
	}

	return;
}

Boolean SNWorld::JudgeGroundPShadow(Int32 x, Int32 y, Int32 z, Boolean* lt, Boolean* rt, Boolean* lb, Boolean* rb)
{
	Boolean ret = false;
	Int32 step_x = 0;
	Int32 step_y = 0;

	Int32 ref_x = x;
	Int32 ref_y = y;
	Int32 ref_z = z;

	Int32 srch_cnt;

	Int32 near_shadow_u = false;
	Int32 near_shadow_r = false;
	Int32 near_shadow_b = false;
	Int32 near_shadow_l = false;

	*lt = false;
	*rt = false;
	*lb = false;
	*rb = false;

	switch (GlobalLight)
	{
	case SNWorldDirN:
		step_x = 0;
		step_y = -1;
		break;
	case SNWorldDirNE:
		step_x = 1;
		step_y = -1;
		break;
	case SNWorldDirE:
		step_x = 1;
		step_y = 0;
		break;
	case SNWorldDirSE:
		step_x = 1;
		step_y = 1;
		break;
	case SNWorldDirS:
		step_x = 0;
		step_y = 1;
		break;
	case SNWorldDirSW:
		step_x = -1;
		step_y = 1;
		break;
	case SNWorldDirW:
		step_x = -1;
		step_y = 0;
		break;
	case SNWorldDirNW:
		step_x = -1;
		step_y = -1;
		break;
	default:
		step_x = 0;
		step_y = -1;
		break;
	}


	ref_x += step_x;
	ref_y += step_y;
	ref_z += 1;

	srch_cnt = 0;

	while (NearbySpace.RefSpace(ref_x, ref_y, ref_z) &&
			(SNSystemConfig::GroundPShadowSearchRange >= srch_cnt))
	{
		ret = false;

		switch (GlobalLight)
		{
		case SNWorldDirN:
		case SNWorldDirS:
		case SNWorldDirE:
		case SNWorldDirW:
			ret |= NearbySpace.IsShadowBlocked(ref_x, ref_y, ref_z);
			ret |= NearbySpace.IsShadowBlocked(ref_x, ref_y, ref_z + 1);
			ref_x += step_x;
			ref_y += step_y;
			ref_z += 2;
			break;
		case SNWorldDirNE:
		case SNWorldDirSE:
		case SNWorldDirSW:
		case SNWorldDirNW:
			ret |= NearbySpace.IsShadowBlocked(ref_x, ref_y, ref_z);
			ret |= NearbySpace.IsShadowBlocked(ref_x, ref_y, ref_z + 1);
			ret |= NearbySpace.IsShadowBlocked(ref_x, ref_y, ref_z + 2);
			near_shadow_u |= NearbySpace.IsShadowBlocked(ref_x, ref_y - 1, ref_z);
			near_shadow_u |= NearbySpace.IsShadowBlocked(ref_x, ref_y - 1, ref_z + 1);
			near_shadow_u |= NearbySpace.IsShadowBlocked(ref_x, ref_y - 1, ref_z + 2);
			near_shadow_r |= NearbySpace.IsShadowBlocked(ref_x + 1, ref_y, ref_z);
			near_shadow_r |= NearbySpace.IsShadowBlocked(ref_x + 1, ref_y, ref_z + 1);
			near_shadow_r |= NearbySpace.IsShadowBlocked(ref_x + 1, ref_y, ref_z + 2);
			near_shadow_b |= NearbySpace.IsShadowBlocked(ref_x, ref_y + 1, ref_z);
			near_shadow_b |= NearbySpace.IsShadowBlocked(ref_x, ref_y + 1, ref_z + 1);
			near_shadow_b |= NearbySpace.IsShadowBlocked(ref_x, ref_y + 1, ref_z + 2);
			near_shadow_l |= NearbySpace.IsShadowBlocked(ref_x - 1, ref_y, ref_z);
			near_shadow_l |= NearbySpace.IsShadowBlocked(ref_x - 1, ref_y, ref_z + 1);
			near_shadow_l |= NearbySpace.IsShadowBlocked(ref_x - 1, ref_y, ref_z + 2);
			ref_x += step_x;
			ref_y += step_y;
			ref_z += 3;
			break;
		}

		if (ret)
		{
			break;
		}

		srch_cnt++;
	}

	if (!ret)
	{
		switch (GlobalLight)
		{
		case SNWorldDirNE:
			near_shadow_u |= NearbySpace.IsShadowBlocked(x, y - 1, z + 1);
			near_shadow_r |= NearbySpace.IsShadowBlocked(x + 1, y, z + 1);
			*lt = near_shadow_l && near_shadow_u;
			*rb = near_shadow_r && near_shadow_b;
			break;
		case SNWorldDirSE:
			near_shadow_r |= NearbySpace.IsShadowBlocked(x + 1, y, z + 1);
			near_shadow_b |= NearbySpace.IsShadowBlocked(x, y + 1, z + 1);
			*rt = near_shadow_r && near_shadow_u;
			*lb = near_shadow_l && near_shadow_b;
			break;
		case SNWorldDirSW:
			near_shadow_b |= NearbySpace.IsShadowBlocked(x, y + 1, z + 1);
			near_shadow_l |= NearbySpace.IsShadowBlocked(x - 1, y, z + 1);
			*lt = near_shadow_l && near_shadow_u;
			*rb = near_shadow_r && near_shadow_b;
			break;
		case SNWorldDirNW:
			near_shadow_u |= NearbySpace.IsShadowBlocked(x, y - 1, z + 1);
			near_shadow_l |= NearbySpace.IsShadowBlocked(x - 1, y, z + 1);
			*rt = near_shadow_r && near_shadow_u;
			*lb = near_shadow_l && near_shadow_b;
			break;
		}
	}

	return ret;
}


Void SNWorld::JudgeGroundLight(Int32 x, Int32 y, Int32 z, Boolean* top, Boolean* left, Boolean* right)
{
	Int32 cnt_x;
	Int32 cnt_y;
	Int32 cnt_z;
	Int32 dx = 0;
	Int32 dy = 0;
	Int32 dz = 0;
	Boolean tmp_top = false;
	Boolean tmp_left = false;
	Boolean tmp_right = false;

	Float32 dist2;
	Float32 range_dist2 = SNSystemConfig::GroundLightSearchRange * SNSystemConfig::GroundLightSearchRange + 1;

	SNWNearbyObject* obj_ptr = nullptr;

	*top = false;
	*left = false;
	*right = false;

	for (cnt_z = z - SNSystemConfig::GroundLightSearchRange; cnt_z < z + SNSystemConfig::GroundLightSearchRange; cnt_z++)
	{
		for (cnt_y = y - SNSystemConfig::GroundLightSearchRange; cnt_y < y + SNSystemConfig::GroundLightSearchRange; cnt_y++)
		{
			for (cnt_x = x - SNSystemConfig::GroundLightSearchRange; cnt_x < x + SNSystemConfig::GroundLightSearchRange; cnt_x++)
			{
				if ((x < cnt_x) || (y < cnt_y) || (z < cnt_z))
				{
					dx = x - cnt_x;
					dy = y - cnt_y;
					dz = z - cnt_z;

					dist2 = (Float32)(dx * dx + dy * dy + dz * dz);

					if (dist2 < range_dist2)
					{
						if (NearbySpace.IsLightBlocked(cnt_x, cnt_y, cnt_z))
						{
							if (!NearbySpace.ExistShadowBlock(x, y, z, cnt_x, cnt_y, cnt_z))
							{
								// 最近の光源オブジェクトを記憶する
								obj_ptr = NearbySpace.RefObjectG(cnt_x, cnt_y, cnt_z);
								// Topの影キャンセル判定
								if (obj_ptr->Pos.Z > z)
								{
									*top = true;
								}

								// leftの影キャンセル判定
								if (obj_ptr->Pos.Y > y)
								{
									*left = true;
								}

								// rightの影キャンセル判定
								if (obj_ptr->Pos.X > x)
								{
									*right = true;
								}
							}
						}
					}
				}
			}
		}
	}

	return;
}


Void SNWorld::UpdateWorldTime()
{
	WorldTime += WorldTimeAcc;

	if (WorldTime >= SNSystemConfig::FPS)
	{
		WorldTime = 0;
		TimeMin++;

		if (TimeMin >= 60)
		{
			TimeMin = 0;
			TimeHour++;

			if (TimeHour >= 24)
			{
				TimeHour = 0;
				TimeDay++;
			}
		}
	}

	GlobalLight = TimeToGlobalLight[TimeHour];

	return;
}
