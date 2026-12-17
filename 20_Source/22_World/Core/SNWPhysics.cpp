#include "SNWPhysics.h"
#include "SNMath.h"
#include "SNWindowsAPI.h"

SNWPhysics::SNWPhysics()
{
	Int32 cnt;

	Space = nullptr;
	GlobalObject = nullptr;

	FloorBlockNum = 0;

	for (cnt = 0; cnt < SNPhysicsNearbyBlockMax; cnt++)
	{
		FloorBlockList[cnt].NearbyObj = nullptr;
		FloorBlockList[cnt].Dist2 = 0x7FFFFFFF;
	}

	return;
}

SNWPhysics::~SNWPhysics()
{
	return;
}

// 初期化
Void SNWPhysics::Initialize()
{
	Int32 cnt;

	Space = nullptr;
	GlobalObject = nullptr;

	FloorBlockNum = 0;

	for (cnt = 0; cnt < SNPhysicsNearbyBlockMax; cnt++)
	{
		FloorBlockList[cnt].NearbyObj = nullptr;
		FloorBlockList[cnt].Dist2 = 0x7FFFFFFF;
	}

	return;
}

// 終了
Void SNWPhysics::Terminate()
{
	return;
}

// 更新
Void SNWPhysics::Update()
{
	SNWObjectBase* obj;
	SNWObjectInfo* info;

	// 今はPC1個だけを対象に処理しているが
	// 最終的には全オブジェクトを対象に処理するように変更する

	// 周辺空間除外範囲のオブジェクトは更新対象としない

	obj = GlobalObject->RefObject(SNWGlobalObjectPlayer);

	info = obj->RefInfo();

	if (info->Enable)
	{
		// 床面ブロック取得
		FloorBlockNum = GetNearbyBlockFloor(info, FloorBlockList);

		// 速度更新
		UpdateObjectSpeed(info);

		// 位置更新
		UpdateObjectPos(info);
	}

	return;
}

// 周辺空間設定
Void SNWPhysics::SetSpace(SNWNearbySpace* space)
{
	Space = space;

	return;
}

// グローバルオブジェクト設定
Void SNWPhysics::SetGlobalObject(SNWGlobalObject* gobj)
{
	GlobalObject = gobj;

	return;
}

// オブジェクトの速度更新
Void SNWPhysics::UpdateObjectSpeed(SNWObjectInfo* info)
{
	UInt16 floor_block_code = GetFloorBlockCode();

	info->PhysicsAcc.X = info->Acceleration.X;
	info->Acceleration.X = 0;

	info->PhysicsAcc.Y = info->Acceleration.Y;
	info->Acceleration.Y = 0;


	// 飛行中以外のときは通常の重力計算
	if (info->State != SNWObjectStateFlying)
	{
		info->PhysicsAcc.Z += (info->Acceleration.Z * SNMapchip::Data[floor_block_code].JumpScale);
		info->Acceleration.Z = 0;	// 加速度反映後クリア

		// 落下速度を反映する条件
		if (SNWObjectchip::Data[info->Code].Gravity && info->Gravity)
		{
			info->PhysicsAcc.Z -= (SNGravityGain * SNSystemConfig::FPS / 1000.0f) * SNMapchip::Data[floor_block_code].FallScale;
		}

		info->Speed.X += (info->PhysicsAcc.X - info->Speed.X) * SNMapchip::Data[floor_block_code].MoveScale;
		info->Speed.Y += (info->PhysicsAcc.Y - info->Speed.Y) * SNMapchip::Data[floor_block_code].MoveScale;
		info->Speed.Z += (info->PhysicsAcc.Z - info->Speed.Z);
	}

	// 飛行中は水平移動と同様の計算にする
	else
	{
		info->PhysicsAcc.Z = info->Acceleration.Z;
		info->Acceleration.Z = 0;	// 加速度反映後クリア

		info->Speed.X += (info->PhysicsAcc.X - info->Speed.X) * SNMapchip::Data[floor_block_code].MoveScale;
		info->Speed.Y += (info->PhysicsAcc.Y - info->Speed.Y) * SNMapchip::Data[floor_block_code].MoveScale;
		info->Speed.Z += (info->PhysicsAcc.Z - info->Speed.Z) * SNMapchip::Data[floor_block_code].MoveScale;
	}

	// 極小の値は0にまるめる
	if (SNMath::AbsF(info->Speed.X) < SNMinSpeed)
	{
		info->Speed.X = 0;
	}

	if (SNMath::AbsF(info->Speed.Y) < SNMinSpeed)
	{
		info->Speed.Y = 0;
	}

	if (SNMath::AbsF(info->Speed.Z) < SNMinSpeed)
	{
		info->Speed.Z = 0;
	}

	// 最大速度を超えている場合は最大速度にまるめる
	info->Speed.X = SNMath::SaturateF(info->Speed.X, -1 * SNMaxSpeed, SNMaxSpeed);
	info->Speed.Y = SNMath::SaturateF(info->Speed.Y, -1 * SNMaxSpeed, SNMaxSpeed);
	info->Speed.Z = SNMath::SaturateF(info->Speed.Z, -1 * SNMaxSpeed, SNMaxSpeed);

	return;
}

// オブジェクトの座標更新
Void SNWPhysics::UpdateObjectPos(SNWObjectInfo* info)
{
	SNWorldPos pos_from;
	SNWorldPos pos_to;
	Int32 from_x;
	Int32 from_y;
	Int32 from_z;
	Int32 to_x;
	Int32 to_y;
	Int32 to_z;

	Float32 dx;
	Float32 dy;
	Float32 dz;

	Float32 dx_abs;
	Float32 dy_abs;
	Float32 dz_abs;

	SNWObjectInfo obj_info = *info;
	Boolean col = false;

	SNWObjectInfo obj_tmp;
	SNWObjectInfo obj_x;
	SNWObjectInfo obj_y;
	SNWObjectInfo obj_z;

	// 移動前の周辺空間座標計算
	pos_from =
	{
		obj_info.Pos.X - Space->GetBasePos()->X,
		obj_info.Pos.Y - Space->GetBasePos()->Y,
		obj_info.Pos.Z - Space->GetBasePos()->Z
	};

	from_x = SNMath::FloorToInt(pos_from.X);
	from_y = SNMath::FloorToInt(pos_from.Y);
	from_z = SNMath::FloorToInt(pos_from.Z);

	// 座標更新
	obj_info.Pos.X += obj_info.Speed.X;
	obj_info.Pos.Y += obj_info.Speed.Y;
	obj_info.Pos.Z += obj_info.Speed.Z;

	// 移動後の周辺空間座標計算
	pos_to =
	{
		obj_info.Pos.X - Space->GetBasePos()->X,
		obj_info.Pos.Y - Space->GetBasePos()->Y,
		obj_info.Pos.Z - Space->GetBasePos()->Z
	};

	to_x = SNMath::FloorToInt(pos_to.X);
	to_y = SNMath::FloorToInt(pos_to.Y);
	to_z = SNMath::FloorToInt(pos_to.Z);

	dx = pos_to.X - pos_from.X;
	dy = pos_to.Y - pos_from.Y;
	dz = pos_to.Z - pos_from.Z;

	dx_abs = SNMath::AbsF(dx);
	dy_abs = SNMath::AbsF(dy);
	dz_abs = SNMath::AbsF(dz);

	// 移動先の侵入可否判定
	col = ColTest(&obj_info);

	// 衝突あり
	if (col)
	{
		// 自動1段登りテスト
		if (dz_abs < SNMinSpeed)
		{
			obj_tmp = obj_info;

			// 歩行中のみ
			if (obj_tmp.State == SNWObjectStateWalk)
			{
				obj_tmp.Pos.Z += 1;
				col = ColTest(&obj_tmp);
				if (!col)
				{
					obj_info = obj_tmp;
				}
			}
		}

		// X軸テスト
		if (col && (dx_abs >= SNMinSpeed))
		{
			obj_x = obj_info;

			obj_x.Speed.X = 0;

			// 正方向
			if (dx > 0)
			{
				obj_x.Pos.X = Space->GetBasePos()->X + to_x;
			}
			// 負方向
			else
			{
				obj_x.Pos.X = Space->GetBasePos()->X + from_x;
			}

			col = ColTest(&obj_x);
			if (!col)
			{
				obj_info = obj_x;
			}
		}

		// Y軸テスト
		if (col && (dy_abs >= SNMinSpeed))
		{
			obj_y = obj_info;

			obj_y.Speed.Y = 0;

			// 正方向
			if (dy > 0)
			{
				obj_y.Pos.Y = Space->GetBasePos()->Y + to_y;
			}
			// 負方向
			else
			{
				obj_y.Pos.Y = Space->GetBasePos()->Y + from_y;
			}

			col = ColTest(&obj_y);
			if (!col)
			{
				obj_info = obj_y;
			}
		}

		// X, Y軸テスト
		if (col && (dx_abs >= SNMinSpeed) && (dy_abs >= SNMinSpeed))
		{
			obj_tmp = obj_info;

			obj_tmp.Pos.X = obj_x.Pos.X;
			obj_tmp.Speed.X = obj_x.Speed.X;

			obj_tmp.Pos.Y = obj_y.Pos.Y;
			obj_tmp.Speed.Y = obj_y.Speed.Y;

			col = ColTest(&obj_tmp);
			if (!col)
			{
				obj_info = obj_tmp;
			}
		}

		// Z軸テスト
		if (col && (dz_abs >= SNMinSpeed))
		{
			obj_z = obj_info;

			obj_z.PhysicsAcc.Z = 0;
			obj_z.Speed.Z = 0;
			// 正方向
			if (dz > 0)
			{
				obj_z.Pos.Z = Space->GetBasePos()->Z + to_z;
			}
			// 負方向
			else
			{
				obj_z.Pos.Z = Space->GetBasePos()->Z + from_z;
			}
			col = ColTest(&obj_z);
			if (!col)
			{
				obj_info = obj_z;
			}
		}

		// X, Z軸テスト
		if (col && (dx_abs >= SNMinSpeed) && (dz_abs >= SNMinSpeed))
		{
			obj_tmp = obj_info;

			obj_tmp.Pos.X = obj_x.Pos.X;
			obj_tmp.Speed.X = obj_x.Speed.X;

			obj_tmp.Pos.Z = obj_z.Pos.Z;
			obj_tmp.PhysicsAcc.Z = 0;
			obj_tmp.Speed.Z = 0;

			col = ColTest(&obj_tmp);
			if (!col)
			{
				obj_info = obj_tmp;
			}
		}

		// Y, Z軸テスト
		if (col && (dy_abs >= SNMinSpeed) && (dz_abs >= SNMinSpeed))
		{
			obj_tmp = obj_info;

			obj_tmp.Pos.Y = obj_y.Pos.Y;
			obj_tmp.Speed.Y = obj_y.Speed.Y;

			obj_tmp.Pos.Z = obj_z.Pos.Z;
			obj_tmp.PhysicsAcc.Z = 0;
			obj_tmp.Speed.Z = 0;

			col = ColTest(&obj_tmp);
			if (!col)
			{
				obj_info = obj_tmp;
			}
		}

		// X, Y, Z軸テスト
		if (col && (dx_abs >= SNMinSpeed) && (dy_abs >= SNMinSpeed) && (dz_abs >= SNMinSpeed))
		{
			obj_tmp = obj_info;

			obj_tmp.Pos.X = obj_x.Pos.X;
			obj_tmp.Speed.X = obj_x.Speed.X;

			obj_tmp.Pos.Y = obj_y.Pos.Y;
			obj_tmp.Speed.Y = obj_y.Speed.Y;

			obj_tmp.Pos.Z = obj_z.Pos.Z;
			obj_tmp.PhysicsAcc.Z = obj_z.PhysicsAcc.Z;
			obj_tmp.Speed.Z = obj_z.Speed.Z;

			col = ColTest(&obj_tmp);
			if (!col)
			{
				obj_info = obj_tmp;
			}
		}
	}

	// 移動先侵入OK時
	else
	{
		// 段差下り判定
		if (dz_abs < SNMinSpeed)
		{
			// 移動先に床がなく、1つ下に床があるかを判定する
			obj_tmp = obj_info;

			// 歩行中のみ
			if (obj_tmp.State == SNWObjectStateWalk)
			{
				// 2段下に床があるかチェック
				obj_tmp.Pos.Z -= 2;
				col = ColTest(&obj_tmp);
				if (col)
				{
					// 1段下が移動可能かチェック
					obj_tmp.Pos.Z += 1;
					col = ColTest(&obj_tmp);
					if (!col)
					{
						obj_info = obj_tmp;
					}
					else
					{
						col = false;
					}
				}
			}
		}
	}

	// 衝突なし
	if (!col)
	{
		// 更新した座標をセット
		info->Pos = obj_info.Pos;
		info->Speed = obj_info.Speed;
		info->PhysicsAcc = obj_info.PhysicsAcc;
	}

	return;
}

Boolean SNWPhysics::ColTest(SNWObjectInfo* obj)
{
	Boolean col = false;
	Int32 test_num;
	SNPhysicsNearbyBlockInfo test_list[SNPhysicsNearbyBlockMax];

	test_num = GetNearbyBlockCenter(obj, test_list);
	col = NearbyBlockCollision(test_num, test_list);

	return col;
}

// オブジェクト重複ブロック取得
Int32 SNWPhysics::GetNearbyBlockCenter(SNWObjectInfo* info, SNPhysicsNearbyBlockInfo* blocklist)
{
	SNWorldPos pos =
	{
		info->Pos.X - Space->GetBasePos()->X,
		info->Pos.Y - Space->GetBasePos()->Y,
		info->Pos.Z - Space->GetBasePos()->Z
	};
	Float32 size_h = SNWObjectchip::Data[info->Code].SizeH - SNCollisionAdjust;
	Float32 size_v = SNWObjectchip::Data[info->Code].SizeV - SNCollisionAdjust;
	Float32 from_x = pos.X + SNGroundBlockSize / 2.0f - (size_h / 2.0f);
	Float32 to_x = pos.X + SNGroundBlockSize / 2.0f + (size_h / 2.0f);
	Float32 from_y = pos.Y + SNGroundBlockSize / 2.0f - (size_h / 2.0f);
	Float32 to_y = pos.Y + SNGroundBlockSize / 2.0f + (size_h / 2.0f);
	Float32 from_z = pos.Z;
	Float32 to_z = pos.Z + size_v;

	return GetNearbyBlockFace(info, blocklist, from_x, to_x, from_y, to_y, from_z, to_z);
}

// オブジェクト床面ブロック取得
Int32 SNWPhysics::GetNearbyBlockFloor(SNWObjectInfo* info, SNPhysicsNearbyBlockInfo* blocklist)
{
	SNWorldPos pos =
	{
		info->Pos.X - Space->GetBasePos()->X,
		info->Pos.Y - Space->GetBasePos()->Y,
		info->Pos.Z - Space->GetBasePos()->Z
	};
	Float32 size_h = SNWObjectchip::Data[info->Code].SizeH - SNCollisionAdjust;
	Float32 size_v = SNWObjectchip::Data[info->Code].SizeV - SNCollisionAdjust;
	Float32 from_x = pos.X + SNGroundBlockSize / 2.0f - (size_h / 2.0f);
	Float32 to_x = pos.X + SNGroundBlockSize / 2.0f + (size_h / 2.0f);
	Float32 from_y = pos.Y + SNGroundBlockSize / 2.0f - (size_h / 2.0f);
	Float32 to_y = pos.Y + SNGroundBlockSize / 2.0f + (size_h / 2.0f);
	Float32 from_z = pos.Z - SNFloorRefPos;
	Float32 to_z = pos.Z + size_v;

	return GetNearbyBlockFace(info, blocklist, from_x, to_x, from_y, to_y, from_z, from_z);
}


Int32 SNWPhysics::GetNearbyBlockFace(SNWObjectInfo* info, SNPhysicsNearbyBlockInfo* blocklist, Float32 from_x, Float32 to_x, Float32 from_y, Float32 to_y, Float32 from_z, Float32 to_z)
{
	Int32 int_from_x = SNMath::FloorToInt(from_x);
	Int32 int_to_x = SNMath::FloorToInt(to_x);
	Int32 int_from_y = SNMath::FloorToInt(from_y);
	Int32 int_to_y = SNMath::FloorToInt(to_y);
	Int32 int_from_z = SNMath::FloorToInt(from_z);
	Int32 int_to_z = SNMath::FloorToInt(to_z);

	Int32 cnt_x;
	Int32 cnt_y;
	Int32 cnt_z;
	Int32 num = 0;

	Float32 delta_x;
	Float32 delta_y;
	Float32 delta_z;

	SNWNearbyObject* obj = nullptr;
	SNPhysicsNearbyBlockInfo* blk_inf;

	for (cnt_z = int_from_z; cnt_z <= int_to_z; cnt_z++)
	{
		for (cnt_y = int_from_y; cnt_y <= int_to_y; cnt_y++)
		{
			for (cnt_x = int_from_x; cnt_x <= int_to_x; cnt_x++)
			{
				if (Space->IsBlocked(cnt_x, cnt_y, cnt_z, SNWNearbyObjectTypeGround) && (num < SNPhysicsNearbyBlockMax))
				{
					// IsBlockedにより有効ブロックであることが確定している
					obj = Space->RefObjectG(cnt_x, cnt_y, cnt_z);

					blk_inf = &blocklist[num];
					blk_inf->NearbyObj = obj;

					delta_x = obj->Pos.X - info->Pos.X;
					delta_y = obj->Pos.Y - info->Pos.Y;
					delta_z = obj->Pos.Z - info->Pos.Z;

					blk_inf->Dist2 = (Int32)(delta_x * delta_x + delta_y * delta_y + delta_z * delta_z);
					num++;
				}
			}
		}
	}

	return num;
}

UInt16 SNWPhysics::GetFloorBlockCode()
{
	Int32 cnt;
	Int32 dist2 = 0x7FFFFFFF;
	UInt16 ret = SNMapchip::SNMapchipBlank;

	for (cnt = 0; cnt < FloorBlockNum; cnt++)
	{
		// 近いブロックがあったらret更新
		if (dist2 > FloorBlockList[cnt].Dist2)
		{
			ret = (UInt16)(intptr_t)FloorBlockList[cnt].NearbyObj->UserData;
			dist2 = FloorBlockList[cnt].Dist2;
		}
	}

	return ret;
}

// 周辺ブロック衝突判定
Boolean SNWPhysics::NearbyBlockCollision(Int32 block_num, SNPhysicsNearbyBlockInfo* blocklist)
{
	Boolean ret = false;
	Int32 cnt;

	for (cnt = 0; cnt < block_num; cnt++)
	{
		if (SNMapchip::Data[(UInt16)(intptr_t)blocklist[cnt].NearbyObj->UserData].Collision)
		{
			ret = true;
			break;
		}

	}

	return ret;
}
