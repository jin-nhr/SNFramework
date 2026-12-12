#include "SNGUIWorldView.h"
#include "SNGraphicsDevice.h"
#include "SNSystemConfig.h"
#include "SNWorld.h"
#include "SNMath.h"
#include "SNGraphicsResManager.h"
#include "SNWindowsAPI.h"

// コンストラクタ
SNGUIWorldView::SNGUIWorldView()
{
	TargetPos = { 0 };

	RangeStart = TargetPos;

	ViewScale = SNWViewScaleNormal;

	FocusVisible = false;

	TransparentFrontGround = SNGUIWorldViewFrontTransparentTypeOff;

	WorkSurfaceSize = {0};

	VisibleMiniMap = false;

	return;
}

// デストラクタ
SNGUIWorldView::~SNGUIWorldView()
{
	return;
}

// View座標設定
Void SNGUIWorldView::SetViewPos(SNWorldPos* pos)
{
	TargetPos = *pos;
	return;
}

// View座標移動
Void SNGUIWorldView::MoveViewPos(SNWorldPos* pos)
{
	TargetPos.X += pos->X;
	TargetPos.Y += pos->Y;
	TargetPos.Z += pos->Z;
	return;
}

Void SNGUIWorldView::SaveFocusRangeStart()
{
	// 現在位置を範囲開始にセット
	RangeStart = TargetPos;

	return;
}

// スケール設定
Void SNGUIWorldView::SetViewScale(Float32 scale)
{
	ViewScale = scale;

	return;
}

Float32 SNGUIWorldView::GetViewScale()
{
	return ViewScale;
}

// 拡大
Void SNGUIWorldView::UpViewScale()
{
	if (ViewScale >= SNWViewScaleNormal)
	{
		ViewScale += SNWViewScaleStepHigh;
	}
	else
	{
		ViewScale += SNWViewScaleStepLow;
	}

	ViewScale = SNMath::SaturateF(ViewScale, SNWViewScaleMin, SNWViewScaleMax);

	return;
}

// 縮小
Void SNGUIWorldView::DownViewScale()
{
	if (ViewScale > SNWViewScaleNormal)
	{
		ViewScale -= SNWViewScaleStepHigh;
	}
	else
	{
		ViewScale -= SNWViewScaleStepLow;
	}

	ViewScale = SNMath::SaturateF(ViewScale, SNWViewScaleMin, SNWViewScaleMax);

	return;
}

// View座標取得
Void SNGUIWorldView::GetViewPos(SNWorldPos* pos)
{
	*pos = TargetPos;

	return;
}

Void SNGUIWorldView::GetRangeStartPos(SNWorldPos* pos)
{
	*pos = RangeStart;

	return;
}

Void SNGUIWorldView::SetVisibleMiniMap(Boolean visible)
{
	VisibleMiniMap = visible;

	return;
}

// 初期化
Void SNGUIWorldView::OnInitialize()
{
	SNRect rect;
	SNSize size;

	// サーフェス生成
	rect = GetRect();

	size.Width = (Int32)(rect.Width / SNWViewScaleMin);
	size.Height = (Int32)(rect.Height / SNWViewScaleMin);

	SNGraphicsDevice::CreateBitmap(&WorkSurface, &size);

	WorkSurface.GetSize(&WorkSurfaceSize);

	return;
}

Void SNGUIWorldView::OnTerminate()
{
	WorkSurface.DeleteBitmap();

	return;
}

Void SNGUIWorldView::OnPreDraw()
{
	// 表示設定の場合、フォーカスを登録する
	if (FocusVisible)
	{
		RegisterFocus();
	}

	SortObject();

	DrawWrokSurface();

	return;
}

Void SNGUIWorldView::SortObject()
{
	SNList* list = SNWorld::GetNearbySpace()->GetList();
	SNListCompareFunc func = nullptr;

	// ソート実行
	list->Sort(CompareDrawObject);

	return;
}

Void SNGUIWorldView::DrawWrokSurface()
{
	SNList* list = SNWorld::GetNearbySpace()->GetList();
	Int32 list_num = list->GetNum();
	Int32 cnt;
	SNListContainer* it;
	SNWorldPos scr_offset;
	SNPoint draw_base;
	SNSize size;
	SNWNearbyObject* obj_ptr;

	// 描画の基点となる座標を求める
	// カメラのターゲット座標と、空間座標(左上底面)の差分を取る
	scr_offset.X = SNWorld::GetNearbySpace()->GetBasePos()->X - TargetPos.X;
	scr_offset.Y = SNWorld::GetNearbySpace()->GetBasePos()->Y - TargetPos.Y;
	scr_offset.Z = SNWorld::GetNearbySpace()->GetBasePos()->Z - TargetPos.Z;

	// 描画基点を計算
	// 中心ブロックの左上までのずれを補正し
	// 周辺空間左上低までのオフセットを計算/加算する
	size = WorkSurfaceSize;
	draw_base.X = (Int32)(size.Width / 2
		- SNMapchip::MapchipCenterOffset.X
		+ (SNMapchip::MapchipStrideX.X * scr_offset.X
			+ SNMapchip::MapchipStrideY.X * scr_offset.Y
			+ SNMapchip::MapchipStrideZ.X * scr_offset.Z));

	draw_base.Y = (Int32)(size.Height / 2
		- SNMapchip::MapchipCenterOffset.Y
		+ (SNMapchip::MapchipStrideX.Y * scr_offset.X
			+ SNMapchip::MapchipStrideY.Y * scr_offset.Y
			+ SNMapchip::MapchipStrideZ.Y * scr_offset.Z));

	SNGraphicsDevice::Begin(&WorkSurface);

	it = list->GetTop();

	// リスト内のオブジェクトループ
	for (cnt = 0; cnt < list_num; cnt++)
	{
		obj_ptr = (SNWNearbyObject*)it->UserData;

		// 対象オブジェクトが範囲内
		if ((SNSystemConfig::NearbySpaceOutRangeH < obj_ptr->Pos.X) &&
			(obj_ptr->Pos.X < SNWNearbySpaceSizeX - SNSystemConfig::NearbySpaceOutRangeH) &&
			(SNSystemConfig::NearbySpaceOutRangeH < obj_ptr->Pos.Y) &&
			(obj_ptr->Pos.Y < SNWNearbySpaceSizeY - SNSystemConfig::NearbySpaceOutRangeH) &&
			(SNSystemConfig::NearbySpaceOutRangeV < obj_ptr->Pos.Z) &&
			(obj_ptr->Pos.Z < SNWNearbySpaceSizeZ - SNSystemConfig::NearbySpaceOutRangeV))
		{
			// オブジェクト描画
			DrawNearbyObject(obj_ptr, &draw_base);
		}

		it = it->Next;
	}

	SNGraphicsDevice::End();

	return;
}

// 描画
Void SNGUIWorldView::OnDraw()
{
	SNRect dst_rect;
	SNRect src_rect;
	SNSize size;
	SNBitmap* bg_bmp = SNGraphicsResManager::GetResource(SNMapchip::MapBGResource);
	SNBitmap* gui_bmp = SNGraphicsResManager::GetResource(SNMapchip::GUIResource);
	SNSize bg_size;
	SNRect bg_rect;
	Int8 cos;
	Int8 sin;
	Int32 time;
	Int32 min;
	Int32 hour;
	Int32 day;

	dst_rect = CalcGlobalRect();
	size = WorkSurfaceSize;
	bg_bmp->GetSize(&bg_size);
	bg_rect.PointX = SNMapchip::MapBGBaseX + SNMapchip::MapBGOffsetX * SNWorld::GetTimeZone();
	bg_rect.PointY = SNMapchip::MapBGBaseY + SNMapchip::MapBGOffsetY * SNWorld::GetTimeZone();
	bg_rect.Width = SNMapchip::MapBGWidth;
	bg_rect.Height = SNMapchip::MapBGHeight;

	// 背景描画
	SNGraphicsDevice::DrawImage(&dst_rect, bg_bmp, &bg_rect, SNAlphaMax);

	src_rect.Width = (Int32)(dst_rect.Width / ViewScale);
	src_rect.Height = (Int32)(dst_rect.Height / ViewScale);
	src_rect.PointX = (size.Width - src_rect.Width) / 2;
	src_rect.PointY = (size.Height - src_rect.Height) / 2;

	// ワールド描画
	SNGraphicsDevice::DrawImage(&dst_rect, &WorkSurface, &src_rect, SNAlphaMax);

	// 前景合成
	SNGraphicsDevice::DrawImage(&dst_rect, bg_bmp, &bg_rect, TimeZoneAlpha);


	if (VisibleMiniMap)
	{
		// ミニマップ描画
		dst_rect.Width = SNGUIDef::MiniMapSize.Width;
		dst_rect.Height = SNGUIDef::MiniMapSize.Height;
		dst_rect.PointX = MiniMapPos.X;
		dst_rect.PointY = MiniMapPos.Y;

		src_rect.Width = (Int32)(dst_rect.Width / MiniMapScale);
		src_rect.Height = (Int32)(dst_rect.Height / MiniMapScale);
		src_rect.PointX = (size.Width - src_rect.Width) / 2;
		src_rect.PointY = (size.Height - src_rect.Height) / 2;

		SNGraphicsDevice::DrawImage(&dst_rect, &WorkSurface, &src_rect, SNGraphicsDevice::SNTileShapeCircle);

		// ミニマップへの前景合成
		SNGraphicsDevice::DrawImage(&dst_rect, bg_bmp, &bg_rect, TimeZoneAlpha, SNGraphicsDevice::SNTileShapeCircle);

		src_rect.PointX = MiniMapFramePos.X;
		src_rect.PointY = MiniMapFramePos.Y;
		src_rect.Width = SNGUIDef::MiniMapSize.Width;
		src_rect.Height = SNGUIDef::MiniMapSize.Height;

		// ミニマップのフレーム描画
		SNGraphicsDevice::DrawImage(&dst_rect, gui_bmp, &src_rect, SNAlphaMax);

		SNWorld::GetWorldTime(&min, &hour, &day);
		time = (min + hour * 60) * 255 / (60 * 24);
		time -= SNTrigFuncOffset;
		cos = SNMath::GetCos(time);
		sin = -1 * SNMath::GetSin(time);

		src_rect.PointX = SNGUIDef::TimeIconPos[SNWorld::GetTimeZone()].X;
		src_rect.PointY = SNGUIDef::TimeIconPos[SNWorld::GetTimeZone()].Y;
		src_rect.Width = SNGUIDef::TimeIconSize.Width;
		src_rect.Height = SNGUIDef::TimeIconSize.Height;

		dst_rect.Width = src_rect.Width;
		dst_rect.Height = src_rect.Height;
		dst_rect.PointX = TimeIconDrawPosCenter.X - src_rect.Width / 2 + TimeIconDrawPos.X * sin / 255;
		dst_rect.PointY = TimeIconDrawPosCenter.Y - src_rect.Height / 2 + TimeIconDrawPos.Y * cos / 255;

		// アイコン描画
		SNGraphicsDevice::DrawImage(&dst_rect, gui_bmp, &src_rect, SNAlphaMax);
	}

	return;
}

// Viewの方向 → ワールドの方位を求める
SNWorldDir SNGUIWorldView::UpToAngle()
{
	return SNWorldDirN;
}
SNWorldDir SNGUIWorldView::UpLeftToAngle()
{
	return SNWorldDirNW;
}
SNWorldDir SNGUIWorldView::UpRightToAngle()
{
	return SNWorldDirNE;
}
SNWorldDir SNGUIWorldView::DownToAngle()
{
	return SNWorldDirS;
}
SNWorldDir SNGUIWorldView::DownLeftToAngle()
{
	return SNWorldDirSW;
}
SNWorldDir SNGUIWorldView::DownRightToAngle()
{
	return SNWorldDirSE;
}
SNWorldDir SNGUIWorldView::LeftToAngle()
{
	return SNWorldDirW;
}
SNWorldDir SNGUIWorldView::RightToAngle()
{
	return SNWorldDirE;
}

// View上 → ワールドでの方位
Void SNGUIWorldView::UpToWorldDirPos(Float32* x, Float32* y)
{
	*y -= CursorSpeed;
	return;
}

// View↓ → ワールドでの方位
Void SNGUIWorldView::DownToWorldDirPos(Float32* x, Float32* y)
{
	*y += CursorSpeed;
	return;
}

// Views← → ワールドでの方位
Void SNGUIWorldView::LeftToWorldDirPos(Float32* x, Float32* y)
{
	*x -= CursorSpeed;
	return;
}

// Views→ → ワールドでの方位
Void SNGUIWorldView::RightToWorldDirPos(Float32* x, Float32* y)
{
	*x += CursorSpeed;
	return;
}

Void SNGUIWorldView::SetFocusVisible(Boolean visible)
{
	FocusVisible = visible;

	return;
}

Void SNGUIWorldView::ChangeTransparentFrontGround()
{
	TransparentFrontGround = (SNGUIWorldViewFrontTransparentType)SNMath::Increment(TransparentFrontGround, (Int32)0, (Int32)SNGUIWorldViewFrontTransparentTypeNum - 1);

	return;
}

Void SNGUIWorldView::CalcLeftTop(SNWorldPos* pos1, SNWorldPos* pos2, SNWorldPos* lt_pos)
{
	SNWorldPos lefttop;
	SNSize size;
	Int32 z;

	// 座標系における左上点を算出
	if (pos1->X < pos2->X)
	{
		lefttop.X = pos1->X;
	}
	else
	{
		lefttop.X = pos2->X;
	}

	if (pos1->Y < pos2->Y)
	{
		lefttop.Y = pos1->Y;
	}
	else
	{
		lefttop.Y = pos2->Y;
	}

	if (pos1->Z < pos2->Z)
	{
		lefttop.Z = pos1->Z;
	}
	else
	{
		lefttop.Z = pos2->Z;
	}

	size.Width = (Int32)SNMath::AbsF(pos1->X - pos2->X) + 1;
	size.Height = (Int32)SNMath::AbsF(pos1->Y - pos2->Y) + 1;
	z = (Int32)SNMath::AbsF(pos1->Z - pos2->Z) + 1;

	lt_pos->X = lefttop.X;
	lt_pos->Y = lefttop.Y;
	lt_pos->Z = lefttop.Z;
	return;
}

Void SNGUIWorldView::CalcoRightBottom(SNWorldPos* lt_pos, SNWorldPos* size, SNWorldPos* rb_pos)
{
	rb_pos->X = lt_pos->X + (size->X - 1);
	rb_pos->Y = lt_pos->Y + (size->Y - 1);
	rb_pos->Z = lt_pos->Z + (size->Z - 1);
	return;
}



// 周辺オブジェクト描画
Void SNGUIWorldView::DrawNearbyObject(SNWNearbyObject* obj, SNPoint* draw_base)
{
	switch (obj->Type)
	{
	case SNWNearbyObjectTypeGround:
		DrawNearbyObjectGround(obj, draw_base);
		DrawNearbyObjectEffectGround(obj, draw_base);
		break;
	case SNWNearbyObjectTypeActiveObject:
		DrawNearbyObjectActiveObject(obj, draw_base);
		break;
	case SNWNearbyObjectTypeStaticObject:

		break;
	case SNWNearbyObjectTypeTempObject:

		break;
	case SNWNearbyObjectTypeFocus:
		DrawNearbyObjectFocus(obj, draw_base);
		break;
	case SNWNearbyObjectTypeObjectShadow:
		DrawNearbyObjectShadow(obj, draw_base);
		break;
	}

	return;
}

Void SNGUIWorldView::DrawNearbyObjectGround(SNWNearbyObject* obj, SNPoint* draw_base)
{
	UInt16 code;
	UInt16 chip_code = (UInt16)(intptr_t)obj->UserData;

	// マップチップ取得
	code = SNMapchip::Data[chip_code].Code[SNWorld::GetAGroundAnimeStep()];

	// 描画
	DrawGround(obj, code, draw_base);

	return;
}

Void SNGUIWorldView::DrawNearbyObjectEffectGround(SNWNearbyObject* obj, SNPoint* draw_base)
{
	UInt64 effect_flg = (UInt64)(intptr_t)obj->Effect[SNWorld::GetGlobalLight()];
	UInt16 code;

	code = 0;

	//////////////////////////////////////////////////
	// 横面の影

	if ((effect_flg & SNWNearbyEffectGroundBitGShadowBase) != 0)
	{
		code = SNMapchip::ShadowCode[SNWorldShadowBase1].Code;
		DrawGround(obj, code, draw_base, SNMapchip::ShadowCode[SNWorldShadowBase1].Alpha);
		code = SNMapchip::ShadowCode[SNWorldShadowBase2].Code;
		DrawGround(obj, code, draw_base, SNMapchip::ShadowCode[SNWorldShadowBase2].Alpha);
	}
	if ((effect_flg & SNWNearbyEffectGroundBitGShadowLLow) != 0)
	{
		code = SNMapchip::ShadowCode[SNWorldShadowLLow].Code;
		DrawGround(obj, code, draw_base, SNMapchip::ShadowCode[SNWorldShadowLLow].Alpha);
	}
	if ((effect_flg & SNWNearbyEffectGroundBitGShadowRLow) != 0)
	{
		code = SNMapchip::ShadowCode[SNWorldShadowRLow].Code;
		DrawGround(obj, code, draw_base, SNMapchip::ShadowCode[SNWorldShadowRLow].Alpha);
	}
	if ((effect_flg & SNWNearbyEffectGroundBitGShadowLMid) != 0)
	{
		code = SNMapchip::ShadowCode[SNWorldShadowLMid].Code;
		DrawGround(obj, code, draw_base, SNMapchip::ShadowCode[SNWorldShadowLMid].Alpha);
	}
	if ((effect_flg & SNWNearbyEffectGroundBitGShadowRMid) != 0)
	{
		code = SNMapchip::ShadowCode[SNWorldShadowRMid].Code;
		DrawGround(obj, code, draw_base, SNMapchip::ShadowCode[SNWorldShadowRMid].Alpha);
	}
	if ((effect_flg & SNWNearbyEffectGroundBitGShadowLHigh) != 0)
	{
		code = SNMapchip::ShadowCode[SNWorldShadowLHigh].Code;
		DrawGround(obj, code, draw_base, SNMapchip::ShadowCode[SNWorldShadowLHigh].Alpha);
	}
	if ((effect_flg & SNWNearbyEffectGroundBitGShadowRHigh) != 0)
	{
		code = SNMapchip::ShadowCode[SNWorldShadowRHigh].Code;
		DrawGround(obj, code, draw_base, SNMapchip::ShadowCode[SNWorldShadowRHigh].Alpha);
	}

	//////////////////////////////////////////////////
	// 境界
	if ((effect_flg & SNWNearbyEffectGroundBitBorderU) != 0)
	{
		code = SNMapchip::BorderCode[SNWorldGroundBorderDirR].Code;
		DrawGround(obj, code, draw_base, SNMapchip::BorderCode[SNWorldGroundBorderDirR].Alpha);
	}
	if ((effect_flg & SNWNearbyEffectGroundBitBorderL) != 0)
	{
		code = SNMapchip::BorderCode[SNWorldGroundBorderDirL].Code;
		DrawGround(obj, code, draw_base, SNMapchip::BorderCode[SNWorldGroundBorderDirL].Alpha);
	}

	if ((effect_flg & SNWNearbyEffectGroundBitBorderR) != 0)
	{
		code = SNMapchip::BorderCode[SNWorldGroundBorderDirRB].Code;
		DrawGround(obj, code, draw_base, SNMapchip::BorderCode[SNWorldGroundBorderDirRB].Alpha);
	}

	if ((effect_flg & SNWNearbyEffectGroundBitBorderB) != 0)
	{
		code = SNMapchip::BorderCode[SNWorldGroundBorderDirLB].Code;
		DrawGround(obj, code, draw_base, SNMapchip::BorderCode[SNWorldGroundBorderDirLB].Alpha);
	}

	if ((effect_flg & SNWNearbyEffectGroundBitBorderSideR) != 0)
	{
		code = SNMapchip::BorderCode[SNWorldGroundBorderSideR].Code;
		DrawGround(obj, code, draw_base, SNMapchip::BorderCode[SNWorldGroundBorderSideR].Alpha);
	}

	if ((effect_flg & SNWNearbyEffectGroundBitBorderSideL) != 0)
	{
		code = SNMapchip::BorderCode[SNWorldGroundBorderSideL].Code;
		DrawGround(obj, code, draw_base, SNMapchip::BorderCode[SNWorldGroundBorderSideL].Alpha);
	}

	if ((effect_flg & SNWNearbyEffectGroundBitBorderBottom) != 0)
	{
		code = SNMapchip::BorderCode[SNWorldGroundBorderBottom].Code;
		DrawGround(obj, code, draw_base, SNMapchip::BorderCode[SNWorldGroundBorderBottom].Alpha);
	}

	//////////////////////////////////////////////////
	// 上面の影
	if ((effect_flg & SNWNearbyEffectGroundBitPShadowT) != 0)
	{
		code = SNMapchip::ShadowCode[SNWorldShadowTop].Code;
		DrawGround(obj, code, draw_base, SNMapchip::ShadowCode[SNWorldShadowTop].Alpha);
	}

	else
	{
		// 上面全体の影ではないときは個別に描画する

		if ((effect_flg & SNWNearbyEffectGroundBitPShadowTUL) != 0)
		{
			code = SNMapchip::ShadowCode[SNWorldShadowTUL].Code;
			DrawGround(obj, code, draw_base, SNMapchip::ShadowCode[SNWorldShadowTUL].Alpha);
		}

		if ((effect_flg & SNWNearbyEffectGroundBitPShadowTUR) != 0)
		{
			code = SNMapchip::ShadowCode[SNWorldShadowTUR].Code;
			DrawGround(obj, code, draw_base, SNMapchip::ShadowCode[SNWorldShadowTUR].Alpha);
		}
		
		if ((effect_flg & SNWNearbyEffectGroundBitPShadowTBR) != 0)
		{
			code = SNMapchip::ShadowCode[SNWorldShadowTBR].Code;
			DrawGround(obj, code, draw_base, SNMapchip::ShadowCode[SNWorldShadowTBR].Alpha);
		}

		if ((effect_flg & SNWNearbyEffectGroundBitPShadowTBL) != 0)
		{
			code = SNMapchip::ShadowCode[SNWorldShadowTBL].Code;
			DrawGround(obj, code, draw_base, SNMapchip::ShadowCode[SNWorldShadowTBL].Alpha);
		}
	}

	return;
}


Void SNGUIWorldView::DrawNearbyObjectActiveObject(SNWNearbyObject* obj, SNPoint* draw_base)
{
	SNWObjectBase* obj_ptr = (SNWObjectBase*)obj->UserData;

	UInt8 act_state = obj_ptr->GetActState();
	UInt8 anm_step = obj_ptr->GetAnimeStep();
	SNWorldDir obj_dir = obj_ptr->GetDir();

	UInt16 code = obj_ptr->GetCode();

	// 描画
	DrawActiveObject(obj, obj_ptr->GetCode(), obj_dir, act_state, anm_step, draw_base);

	return;
}


// フォーカス描画
Void SNGUIWorldView::DrawNearbyObjectFocus(SNWNearbyObject* obj, SNPoint* draw_base)
{
	Int32 x, y, z;

	x = (Int32)obj->Pos.X;
	y = (Int32)obj->Pos.Y;
	z = (Int32)obj->Pos.Z;

	if (SNWorld::GetNearbySpace()->IsBlocked(x, y, z, SNWNearbyObjectTypeGround))
	{
		DrawGround(obj, SNMapchip::SelectedCode, draw_base);
	}

	DrawGround(obj, SNMapchip::FocusCode, draw_base);

	return;
}

// オブジェクトの影描画
Void SNGUIWorldView::DrawNearbyObjectShadow(SNWNearbyObject* obj, SNPoint* draw_base)
{
	DrawGround(
		obj, 
		SNMapchip::ShadowCode[(Int32)(intptr_t)obj->UserData].Code, 
		draw_base, 
		SNMapchip::ShadowCode[(Int32)(intptr_t)obj->UserData].Alpha);

	return;
}

Void SNGUIWorldView::DrawGround(SNWNearbyObject* obj, UInt16 code, SNPoint* draw_base)
{
	DrawGround(obj, code, draw_base, SNAlphaMax);

	return;
}

Void SNGUIWorldView::DrawGround(SNWNearbyObject* obj, UInt16 code, SNPoint* draw_base, UInt8 alpha)
{
	SNPoint pos;
	SNRect src_rect;
	SNRect dst_rect;
	Float32 a_gain = 0.0f;

	// チップ側の矩形取得
	SNMapchip::CodeToRect(code, &src_rect);

	// チップの描画先座標計算
	CalcMapchipDrawPos(obj, draw_base, &pos);

	dst_rect.PointX = pos.X;
	dst_rect.PointY = pos.Y;
	dst_rect.Width = src_rect.Width;
	dst_rect.Height = src_rect.Height;

	// 手前ブロック透過h判定
	a_gain = JudgeFrontTransparent(obj, &dst_rect);

	// マップチップ本体を描画
	SNGraphicsDevice::DrawImage(
		&dst_rect,
		SNGraphicsResManager::GetResource(SNMapchip::MapchipResource),
		&src_rect,
		(UInt8)(alpha * a_gain));

	return;
}


Void SNGUIWorldView::DrawActiveObject(SNWNearbyObject* obj, UInt16 code, SNWorldDir obj_dir, UInt8 act_state, UInt8 anm_step, SNPoint* draw_base)
{
	SNPoint pos;
	SNWorldPos* segment = &obj->Segment;
	Float32 segment_offset = SNWObjectchip::Data[code].ImgSize.Height - (segment->Z + 1) * SegmentHeight;
	Int32 size_h = (Int32)SNWObjectchip::Data[code].SizeH;
	Int32 size_v = (Int32)SNWObjectchip::Data[code].SizeV;
	SNRect src_rect;
	SNRect dst_rect;
	Float32 a_gain = 0.0f;
	SNWObjectInfo* obj_info = ((SNWObjectBase*)(intptr_t)obj->UserData)->RefInfo();
	SNColor* color;

	// 一番手前のセグメントを描画対象とする
	if ((segment->X == size_h - 1) && (segment->Y == size_h - 1))
	{
		// チップ側の矩形取得
		SNWObjectchip::CodeToRect(code, obj_dir, act_state, anm_step, &src_rect);

		// チップの描画先座標計算
		CalcObjectchipDrawPos(obj, draw_base, &pos);

		
		// 一番高所のセグメントは残りの高さを描画対象にする
		if (segment->Z == size_v - 1)
		{
			src_rect.Height = (Int32)(segment_offset + SegmentHeight);

			dst_rect.PointX = pos.X
				+ SNMapchip::MapchipBottomCenterOffset.X
				- SNWObjectchip::Data[code].imgCenterOffset.X;
			dst_rect.PointY = (Int32)(pos.Y
				+ SNMapchip::MapchipBottomCenterOffset.Y
				- SNWObjectchip::Data[code].imgCenterOffset.Y);
			dst_rect.Width = src_rect.Width;
			dst_rect.Height = src_rect.Height;

		}
		else
		{
			src_rect.PointY = (Int32)(src_rect.PointY + segment_offset);
			src_rect.Height = (Int32)SegmentHeight;

			dst_rect.PointX = pos.X
				+ SNMapchip::MapchipBottomCenterOffset.X
				- SNWObjectchip::Data[code].imgCenterOffset.X;
			dst_rect.PointY = (Int32)(pos.Y
				+ SNMapchip::MapchipBottomCenterOffset.Y
				- SNWObjectchip::Data[code].imgCenterOffset.Y
				+ segment_offset);
			dst_rect.Width = src_rect.Width;
			dst_rect.Height = src_rect.Height;

		}

		// 影描画設定
		if (obj_info->Effect & SNWObjectEffectShadow)
		{
			color = (SNColor*)&ObjectShadowColor;
		}
		else
		{
			color = (SNColor*)&ObjectNormalColor;
		}

		// 手前ブロック透過h判定
		a_gain = JudgeFrontTransparent(obj, &dst_rect);

		// チップ本体を描画
		SNGraphicsDevice::DrawImage(
			&dst_rect,
			SNGraphicsResManager::GetResource(SNWObjectchip::ObjectchipResource),
			&src_rect,
			(UInt8)(SNAlphaMax * a_gain),
			color);
	}

	return;
}

Void SNGUIWorldView::CalcMapchipDrawPos(SNWNearbyObject* obj, SNPoint* draw_base, SNPoint* out)
{
	SNWorldPos* pos = &obj->Pos;
	// 描画座標計算
	out->X = (Int32)(draw_base->X
		+ (SNMapchip::MapchipStrideX.X * pos->X
			+ SNMapchip::MapchipStrideY.X * pos->Y
			+ SNMapchip::MapchipStrideZ.X * pos->Z));
	out->Y = (Int32)(draw_base->Y
		+ (SNMapchip::MapchipStrideX.Y * pos->X
			+ SNMapchip::MapchipStrideY.Y * pos->Y
			+ SNMapchip::MapchipStrideZ.Y * pos->Z));
	return;
}


Void SNGUIWorldView::CalcObjectchipDrawPos(SNWNearbyObject* obj, SNPoint* draw_base, SNPoint* out)
{
	SNWNearbySpace* space = SNWorld::GetNearbySpace();
	SNWorldPos pos = *(SNWorldPos*)&((SNWObjectBase*)(obj->UserData))->RefInfo()->Pos;

	pos.X -= space->GetBasePos()->X;
	pos.Y -= space->GetBasePos()->Y;
	pos.Z -= space->GetBasePos()->Z;

	// 描画座標計算
	out->X = (Int32)(draw_base->X
		+ (SNMapchip::MapchipStrideX.X * pos.X
			+ SNMapchip::MapchipStrideY.X * pos.Y
			+ SNMapchip::MapchipStrideZ.X * pos.Z));
	out->Y = (Int32)(draw_base->Y
		+ (SNMapchip::MapchipStrideX.Y * pos.X
			+ SNMapchip::MapchipStrideY.Y * pos.Y
			+ SNMapchip::MapchipStrideZ.Y * pos.Z));
	return;
}

Float32 SNGUIWorldView::JudgeFrontTransparent(SNWNearbyObject* obj, SNRect* dst_rect)
{
	Float32 ret = TransGainOff;
	Int32 dx = 0;
	Int32 dy = 0;
	Int32 dist2 = 0;
	Float32 target_z;

	switch (obj->Type)
	{
	case SNWNearbyObjectTypeActiveObject:
	case SNWNearbyObjectTypeStaticObject:
	case SNWNearbyObjectTypeTempObject:
		target_z = ((SNWObjectBase*)obj->UserData)->RefInfo()->Pos.Z;
		break;
	default:
		target_z = obj->Pos.Z;
		break;
	}

	dx = dst_rect->PointX - (WorkSurfaceSize.Width / 2);
	dy = dst_rect->PointY - (WorkSurfaceSize.Height / 2);

	dist2 = dx * dx + dy * dy;

	// 高さが一定以上、かつ一定範囲内の場合は透過率を変更
	if ((target_z > SNSystemConfig::WorldNearbySpaceSizeV + TransRangeMinZ + FrontTransZ[TransparentFrontGround]) &&
		(dist2 < TransViewRange * TransViewRange))
	{
		ret = FrontTransAlpha[TransparentFrontGround];
	}

	return ret;
}


Void SNGUIWorldView::RegisterFocus()
{
	SNWorldPos range_st;
	SNWorldPos range_ed;
	SNWorldPos write_pos = { 0.0f };
	Int32 from_x;
	Int32 from_y;
	Int32 from_z;
	Int32 to_x;
	Int32 to_y;
	Int32 to_z;
	Int32 step_x = 1;
	Int32 step_y = 1;
	Int32 step_z = 1;
	Int32 pos_x = 0;
	Int32 pos_y = 0;
	Int32 pos_z = 0;

	GetRangeStartPos(&range_st);
	GetViewPos(&range_ed);

	from_x = SNMath::FloorToInt(range_st.X);
	from_y = SNMath::FloorToInt(range_st.Y);
	from_z = SNMath::FloorToInt(range_st.Z);

	to_x = SNMath::FloorToInt(range_ed.X);
	to_y = SNMath::FloorToInt(range_ed.Y);
	to_z = SNMath::FloorToInt(range_ed.Z);

	if (to_x < from_x)
	{
		step_x = -1;
	}
	if (to_y < from_y)
	{
		step_y = -1;
	}
	if (to_z < from_z)
	{
		step_z = -1;
	}

	// 範囲ループ
	for (pos_z = from_z; pos_z != (to_z + step_z); pos_z += step_z)
	{
		write_pos.Z = (Float32)pos_z;

		for (pos_y = from_y; pos_y != (to_y + step_y); pos_y += step_y)
		{
			write_pos.Y = (Float32)pos_y;

			for (pos_x = from_x; pos_x != (to_x + step_x); pos_x += step_x)
			{
				write_pos.X = (Float32)pos_x;

				SNWorld::GetNearbySpace()->RegisterFocus(&write_pos);
			}
		}
	}

	return;
}

// ソート用比較関数
Boolean SNGUIWorldView::CompareDrawObject(Void* a, Void* b)
{
	Boolean ret = false;
	SNWNearbyObject* a_obj = (SNWNearbyObject*)a;
	SNWNearbyObject* b_obj = (SNWNearbyObject*)b;
	SNWNearbyObjectType at = a_obj->Type;
	SNWNearbyObjectType bt = b_obj->Type;


	if (a_obj->Dist2 > b_obj->Dist2)
	{
		ret = true;
	}
	else if (a_obj->Dist2 < b_obj->Dist2)
	{
		ret = false;
	}
	// 種別の値が小さい
	else if (at < bt)
	{
		ret = true;
	}

	return ret;
}
