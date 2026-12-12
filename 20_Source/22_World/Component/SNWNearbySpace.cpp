#include "SNWNearbySpace.h"
#include "SNWindowsAPI.h"
#include "SNMath.h"
#include "SNMapchip.h"
#include "SNWorld.h"
#include "SNWObjectchip.h"

SNWNearbySpace::SNWNearbySpace()
{
	TimeStamp = 0;
	BasePos = {0};
	ZeroMemory((Void*)Object, sizeof(Object));
	ZeroMemory((Void*)NearbySpace, sizeof(NearbySpace));
	ObjectNum = 0;

	return;

}
SNWNearbySpace::~SNWNearbySpace()
{
	return;
}

Void SNWNearbySpace::Initialize()
{
	// リスト確保
	ObjectList.Allocate(SNWNearbyObjectNum);

	return;
}

Void SNWNearbySpace::Terminate()
{
	ObjectList.Free();
	return;
}

// 基点座標更新
Void SNWNearbySpace::UpdateStart(SNWorldPos* cur_pos, UInt32 world_time)
{
	TimeStamp = world_time;

	// 基点を計算
	BasePos.X = (Float32)SNMath::FloorToInt(cur_pos->X - SNSystemConfig::WorldNearbySpaceSizeH);
	BasePos.Y = (Float32)SNMath::FloorToInt(cur_pos->Y - SNSystemConfig::WorldNearbySpaceSizeH);
	BasePos.Z = (Float32)SNMath::FloorToInt(cur_pos->Z - SNSystemConfig::WorldNearbySpaceSizeV);

	ObjectNum = 0;
	ObjectList.Clear();

	return;
}

// 地形データ登録
Void SNWNearbySpace::RegisterGroundData(SNWorldPos* glb_pos, UInt16 code, UInt64* effect)
{
	SNListContainer* it = nullptr;
	SNWNearbyObject* obj_ptr = nullptr;
	SNWNearbySpaceCell* cell_ptr = nullptr;
	Int32 cnt;

	if (ObjectNum < SNWNearbyObjectNum)
	{
		// オブジェクト設定
		obj_ptr = &Object[ObjectNum];
		ObjectNum++;

		obj_ptr->Type = SNWNearbyObjectTypeGround;

		// ローカル座標に変換
		obj_ptr->Pos.X = glb_pos->X - BasePos.X;
		obj_ptr->Pos.Y = glb_pos->Y - BasePos.Y;
		obj_ptr->Pos.Z = glb_pos->Z - BasePos.Z;

		obj_ptr->UserData = (Void*)code;
		
		for (cnt = 0; cnt < SNWorldDirNum; cnt++)
		{
			obj_ptr->Effect[cnt] = effect[cnt];
		}
		obj_ptr->Size.X = 1;
		obj_ptr->Size.Y = 1;
		obj_ptr->Size.Z = 1;
		obj_ptr->Segment.X = 0;
		obj_ptr->Segment.Y = 0;
		obj_ptr->Segment.Z = 0;

		// リスト登録
		it = ObjectList.InsertLast();
		it->UserData = (Void*)obj_ptr;

		// 空間登録
		cell_ptr = &NearbySpace[(Int32)obj_ptr->Pos.Z][(Int32)obj_ptr->Pos.Y][(Int32)obj_ptr->Pos.X];

		cell_ptr->ObjectG = obj_ptr;
		cell_ptr->TimeStampG = TimeStamp;
	}
	return;
}

// オブジェクト登録
Void SNWNearbySpace::RegisterGObjectData(SNWObjectBase* obj)
{
	SNListContainer* it = nullptr;
	SNWNearbyObject* obj_ptr = nullptr;
	SNWNearbySpaceCell* cell_ptr = nullptr;
	SNWObjectInfo* obj_info = obj->RefInfo();
	Float32 height = SNWObjectchip::Data[obj->GetCode()].SizeV;
	Int32 cnt_z;
	Int32 cnt;

	Float32 size_h = SNWObjectchip::Data[obj->GetCode()].SizeH;
	Float32 size_v = SNWObjectchip::Data[obj->GetCode()].SizeV;

	// 高さで分割してオブジェクト登録する
	for (cnt_z = 0; cnt_z < size_v; cnt_z++)
	{
		if (ObjectNum < SNWNearbyObjectNum)
		{
			// オブジェクト設定
			obj_ptr = &Object[ObjectNum];
			ObjectNum++;

			obj_ptr->Type = SNWNearbyObjectTypeActiveObject;

			// ローカル座標に変換
			obj_ptr->Pos.X = obj_info->Pos.X - BasePos.X;
			obj_ptr->Pos.Y = obj_info->Pos.Y - BasePos.Y;
			obj_ptr->Pos.Z = obj_info->Pos.Z - BasePos.Z + cnt_z;

			obj_ptr->UserData = (Void*)obj;
			obj_ptr->Size.X = size_h;
			obj_ptr->Size.Y = size_h;
			obj_ptr->Size.Z = 1.0f;
			obj_ptr->Segment.X = 0;
			obj_ptr->Segment.Y = 0;
			obj_ptr->Segment.Z = (Float32)cnt_z;

			// リスト登録
			it = ObjectList.InsertLast();
			it->UserData = (Void*)obj_ptr;

			// 空間登録
			cell_ptr = &NearbySpace[(Int32)obj_ptr->Pos.Z][(Int32)obj_ptr->Pos.Y][(Int32)obj_ptr->Pos.X];

			for (cnt = 0; cnt < SNWNearbySpaceObjectNum; cnt++)
			{
				// 空きがあれば登録
				if (cell_ptr->TimeStampO[cnt] != TimeStamp)
				{
					cell_ptr->ObjectO[cnt] = obj_ptr;
					cell_ptr->TimeStampO[cnt] = TimeStamp;
					break;
				}
			}
		}
	}

	return;
}


Boolean SNWNearbySpace::RegisterGroundEffectToSpace(SNWNearbyObject* obj_ptr, SNWorldDir glb_light, UInt64 effect)
{
	Boolean ret = false;

	if (obj_ptr->Effect[glb_light] != effect)
	{
		obj_ptr->Effect[glb_light] = effect;
		ret = true;
	}

	return ret;
}


// フォーカス登録
// フォーカスの登録はワールドではなくViewで実施するため
// 距離計算なども行っておく必要がある
Void SNWNearbySpace::RegisterFocus(SNWorldPos* glb_pos)
{
	SNListContainer* it = nullptr;
	SNWNearbyObject* obj_ptr = nullptr;
	Float32 dx;
	Float32 dy;
	Float32 dz;

	if (ObjectNum < SNWNearbyObjectNum)
	{
		// オブジェクト設定
		obj_ptr = &Object[ObjectNum];
		ObjectNum++;

		obj_ptr->Type = SNWNearbyObjectTypeFocus;

		// ローカル座標に変換
		obj_ptr->Pos.X = glb_pos->X - BasePos.X;
		obj_ptr->Pos.Y = glb_pos->Y - BasePos.Y;
		obj_ptr->Pos.Z = glb_pos->Z - BasePos.Z;

		obj_ptr->UserData = 0;	
		obj_ptr->Size.X = 1;
		obj_ptr->Size.Y = 1;
		obj_ptr->Size.Z = 1;
		obj_ptr->Segment.X = 0;
		obj_ptr->Segment.Y = 0;
		obj_ptr->Segment.Z = 0;

		// 距離計算
		dx = SNJinViewH - (obj_ptr->Pos.X + obj_ptr->Size.X);
		dy = SNJinViewH - (obj_ptr->Pos.Y + obj_ptr->Size.Y);
		dz = SNJinViewV - (obj_ptr->Pos.Z + obj_ptr->Size.Z);

		obj_ptr->Dist2 = dx * dx + dy * dy + dz * dz;

		// リスト登録
		it = ObjectList.InsertLast();
		it->UserData = (Void*)obj_ptr;
	}
	return;
}

// 床面検索
Boolean SNWNearbySpace::SearchFloorPos(SNWObjectInfo* obj_info, SNWorldPos* out_pos)
{
	Boolean col = false;
	SNWObjectInfo obj_tmp = *obj_info;
	Int32 cnt = 0;

	obj_tmp.Pos.Z = (Float32)SNMath::FloorToInt(obj_tmp.Pos.Z);

	while (cnt < SNSystemConfig::GroundPShadowSearchRange)
	{
		// 1段下を見る
		obj_tmp.Pos.Z -= 1.0f;

		col = SNWorld::RefPhysics()->ColTest(&obj_tmp);
		if (col)
		{
			*out_pos = obj_tmp.Pos;
			break;
		}

		cnt++;
	}

	return col;
}

// 床面検索
Boolean SNWNearbySpace::SearchCenterFloorPos(SNWorldPos* center_pos, SNWorldPos* out_pos)
{
	Boolean col = false;
	SNWObjectInfo obj_tmp;
	Int32 cnt = 0;

	obj_tmp.Acceleration = { 0 };
	obj_tmp.AnimationStep = 0;
	obj_tmp.Code = SNWObjectchip::WObjectCodeDummy;
	obj_tmp.Effect = 0;
	obj_tmp.Enable = true;
	obj_tmp.FrontDir = SNWorldDirN;
	obj_tmp.Gravity = false;
	obj_tmp.PhysicsAcc = { 0 };
	obj_tmp.PrevState = SNWObjectStateIdle;
	obj_tmp.Speed = { 0 };
	obj_tmp.State = SNWObjectStateIdle;
	obj_tmp.Visible = true;
	obj_tmp.Pos.X = (Float32)SNMath::FloorToInt(center_pos->X);
	obj_tmp.Pos.Y = (Float32)SNMath::FloorToInt(center_pos->Y);
	obj_tmp.Pos.Z = (Float32)SNMath::FloorToInt(center_pos->Z) - 1;

	while (cnt < SNSystemConfig::GroundPShadowSearchRange)
	{
		col = SNWorld::RefPhysics()->ColTest(&obj_tmp);
		if (col)
		{
			*out_pos = obj_tmp.Pos;
			break;
		}

		obj_tmp.Pos.Z -= 1;
		cnt++;
	}

	return col;
}

// グローバルオブジェクトの影登録
Void SNWNearbySpace::RegisterGObjectShadow(SNWObjectBase* obj, SNWorldPos* floor_pos)
{
	SNListContainer* it = nullptr;
	SNWNearbyObject* obj_ptr = nullptr;
	Float32 dx = 0;
	Float32 dy = 0;
	Float32 dz = 0;

	if (ObjectNum < SNWNearbyObjectNum)
	{
		// オブジェクト設定
		obj_ptr = &Object[ObjectNum];
		ObjectNum++;

		obj_ptr->Type = SNWNearbyObjectTypeObjectShadow;

		// ローカル座標に変換
		obj_ptr->Pos.X = obj->RefInfo()->Pos.X - BasePos.X;
		obj_ptr->Pos.Y = obj->RefInfo()->Pos.Y - BasePos.Y;

		// 影が微妙に上下してしまうのを防ぐため
		// オブジェクトが地面から一定以上はなれたときだけ地面側の高さを採用する
		if (SNMath::AbsF((floor_pos->Z + 1) - obj->RefInfo()->Pos.Z - -BasePos.Z) < 0.5f)
		{
			obj_ptr->Pos.Z = obj->RefInfo()->Pos.Z - BasePos.Z;
		}
		else
		{
			obj_ptr->Pos.Z = floor_pos->Z + 1 - BasePos.Z;
		}

		obj_ptr->UserData = (Void*)SNWorldShadowObject1;
		obj_ptr->Size.X = SNWObjectchip::Data[obj->GetCode()].SizeH;
		obj_ptr->Size.Y = SNWObjectchip::Data[obj->GetCode()].SizeH;
		obj_ptr->Size.Z = SNShadowHeight;
		obj_ptr->Segment.X = 0;
		obj_ptr->Segment.Y = 0;
		obj_ptr->Segment.Z = 0;

		// リスト登録
		it = ObjectList.InsertLast();
		it->UserData = (Void*)obj_ptr;
	}

	return;
}

Void SNWNearbySpace::UpdateObjectDist2()
{
	SNListContainer* it = ObjectList.GetTop();
	SNWNearbyObject* obj_ptr;
	SNWObjectBase* obj;
	Int32 cnt;
	SNWorldPos ref_pos;


	Float32 dx = 0;
	Float32 dy = 0;
	Float32 dz = 0;


	for (cnt = 0; cnt < ObjectList.GetNum(); cnt++)
	{
		obj_ptr = (SNWNearbyObject*)it->UserData;

		switch (obj_ptr->Type)
		{
		// オブジェクトの場合は座標更新も行う
		case SNWNearbyObjectTypeActiveObject:
		case SNWNearbyObjectTypeStaticObject:
		case SNWNearbyObjectTypeTempObject:
			obj = (SNWObjectBase*)obj_ptr->UserData;
			ref_pos = obj->RefInfo()->Pos;
			ref_pos.X -= BasePos.X;
			ref_pos.Y -= BasePos.Y;
			ref_pos.Z = ref_pos.Z - BasePos.Z + obj_ptr->Segment.Z + 0.5f;
			break;

		case SNWNearbyObjectTypeObjectShadow:
			ref_pos = obj_ptr->Pos;
			ref_pos.Z += 0.5f;
			break;

		default:
			ref_pos = obj_ptr->Pos;
			break;
		}

		// 距離計算
		dx = SNJinViewH - (ref_pos.X + obj_ptr->Size.X);
		dy = SNJinViewH - (ref_pos.Y + obj_ptr->Size.Y);
		dz = SNJinViewV - (ref_pos.Z + obj_ptr->Size.Z);

		obj_ptr->Dist2 = dx * dx + dy * dy + dz * dz;

		it = it->Next;
	}

	return;
}

// 起点座標取得
SNWorldPos* SNWNearbySpace::GetBasePos()
{
	return &BasePos;
}

UInt32 SNWNearbySpace::GetTimeStamp()
{
	return TimeStamp;
}

SNList* SNWNearbySpace::GetList()
{
	return &ObjectList;
}

// オブジェクト数
UInt32 SNWNearbySpace::GetObjectNum()
{
	return ObjectNum;
}

// オブジェクトアクセス
SNWNearbyObject* SNWNearbySpace::RefObject(Int32 index)
{
	return &Object[index];
}

SNWNearbyObject* SNWNearbySpace::RefObjectG(Int32 x, Int32 y, Int32 z)
{
	SNWNearbyObject* ret = nullptr;
	SNWNearbySpaceCell* cell;

	cell = RefSpace(x, y, z);
	if ((cell != nullptr) && (cell->ObjectG != nullptr) && (cell->TimeStampG == TimeStamp))
	{
		ret = cell->ObjectG;
	}

	return ret;
}

Boolean SNWNearbySpace::RefObjectO(Int32 x, Int32 y, Int32 z, SNWNearbyObject** out_ptr, Int32 obj_num)
{
	Boolean ret = false;
	SNWNearbySpaceCell* cell;

	cell = RefSpace(x, y, z);
	if ((cell != nullptr) && (cell->ObjectO[obj_num] != nullptr) && (cell->TimeStampO[obj_num] == TimeStamp))
	{
		*out_ptr = cell->ObjectO[obj_num];
		ret = true;
	}

	return ret;
}


// 周辺空間アクセス
SNWNearbySpaceCell* SNWNearbySpace::RefSpace(Int32 x, Int32 y, Int32 z)
{
	SNWNearbySpaceCell* ret = nullptr;

	if ((0 <= x) && (x < SNWNearbySpaceSizeX) &&
		(0 <= y) && (y < SNWNearbySpaceSizeY) &&
		(0 <= z) && (z < SNWNearbySpaceSizeZ))
	{
		ret = &NearbySpace[z][y][x];
	}

	return ret;
}

Boolean SNWNearbySpace::IsBlocked(Int32 x, Int32 y, Int32 z, SNWNearbyObjectType type)
{
	Boolean ret = false;
	SNWNearbyObject* top;

	top = RefObjectG(x, y, z);
	if ((top != nullptr) && (top->Type == type))
	{
		ret = true;
	}

	return ret;
}

Boolean SNWNearbySpace::IsShadowBlocked(Int32 x, Int32 y, Int32 z)
{
	Boolean ret = false;
	SNWNearbyObject* top;

	top = RefObjectG(x, y, z);
	if ((top != nullptr) && (top->Type == SNWNearbyObjectTypeGround))
	{
		if (SNMapchip::Data[(Int32)(intptr_t)top->UserData].Shadow)
		{
			ret = true;
		}
	}

	return ret;
}

Boolean SNWNearbySpace::IsLightBlocked(Int32 x, Int32 y, Int32 z)
{
	Boolean ret = false;
	SNWNearbyObject* top;

	top = RefObjectG(x, y, z);
	if ((top != nullptr) && (top->Type == SNWNearbyObjectTypeGround))
	{
		if (SNMapchip::Data[(Int32)(intptr_t)top->UserData].Light)
		{
			ret = true;
		}
	}

	return ret;
}

Boolean SNWNearbySpace::ExistShadowBlock(Int32 from_x, Int32 from_y, Int32 from_z, Int32 to_x, Int32 to_y, Int32 to_z)
{
	Boolean ret = true;
	Boolean route = false;

	Int32 dx = to_x - from_x;
	Int32 dy = to_y - from_y;
	Int32 dz = to_z - from_z;

	Int32 step_x = (dx < 0 ? -1 : 1);
	Int32 step_y = (dy < 0 ? -1 : 1);
	Int32 step_z = (dz < 0 ? -1 : 1);

	if (dx != 0)
	{
		route = SearchRoute(from_x + step_x, from_y, from_z, to_x, to_y, to_z);
	}

	if ((dy != 0) && !route)
	{
		route = SearchRoute(from_x, from_y + step_y, from_z, to_x, to_y, to_z);
	}

	if ((dz != 0) && !route)
	{
		route = SearchRoute(from_x, from_y, from_z + step_z, to_x, to_y, to_z);
	}

	if (route)
	{
		// 遮蔽物なし
		ret = false;
	}
		
	return ret;
}

Boolean SNWNearbySpace::SearchRoute(Int32 from_x, Int32 from_y, Int32 from_z, Int32 to_x, Int32 to_y, Int32 to_z)
{
	Boolean ret = false;


	Int32 dx = to_x - from_x;
	Int32 dy = to_y - from_y;
	Int32 dz = to_z - from_z;

	Int32 step_x = (dx < 0 ? -1 : 1);
	Int32 step_y = (dy < 0 ? -1 : 1);
	Int32 step_z = (dz < 0 ? -1 : 1);

	if ((dx == 0) && (dy == 0) && (dz == 0))
	{
		ret = true;
	}

	else if (IsShadowBlocked(from_x, from_y, from_z))
	{
		ret = false;
	}

	else
	{
		if (dx != 0)
		{
			ret = SearchRoute(from_x + step_x, from_y, from_z, to_x, to_y, to_z);
		}

		if ((dy != 0) && !ret)
		{
			ret = SearchRoute(from_x, from_y + step_y, from_z, to_x, to_y, to_z);
		}

		if ((dz != 0) && !ret)
		{
			ret = SearchRoute(from_x, from_y, from_z + step_z, to_x, to_y, to_z);
		}
	}

	return ret;
}


Boolean SNWNearbySpace::CollisionCellVSSpace(SNWorldPos* cell_pos)
{
	Boolean ret = false;
	SNWorldPos* space_base_pos = GetBasePos();

	// X軸判定
	if ((cell_pos->X <= space_base_pos->X + SNWNearbySpaceSizeX - 1) &&
		(space_base_pos->X <= cell_pos->X) &&

		// Y軸判定
		(cell_pos->Y <= space_base_pos->Y + SNWNearbySpaceSizeY - 1) &&
		(space_base_pos->Y <= cell_pos->Y) &&

		// Z軸判定
		(cell_pos->Z <= space_base_pos->Z + SNWNearbySpaceSizeZ - 1) &&
		(space_base_pos->Z <= cell_pos->Z))
	{
		ret = true;
	}

	return ret;
}
