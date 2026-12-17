#pragma once
#include "SNFrameworkInternal.h"
#include "SNGraphicsResource.h"

class SNMapchip
{
public:
	// マップチップリソース
	static constexpr SNGraphicsResID MapchipResource = SNGraphicsResGUIAndWorld;
	static constexpr SNGraphicsResID MapBGResource = SNGraphicsResGUIAndWorld;
	static constexpr SNGraphicsResID GUIResource = SNGraphicsResGUIAndWorld;

	static constexpr UInt32 MapchipBaseX = 256;
	static constexpr UInt32 MapchipBaseY = 0;

	static constexpr UInt32 MapchipOffsetX = 0;
	static constexpr UInt32 MapchipOffsetY = 384;

	static constexpr UInt32 MapBGBaseX = 4;
	static constexpr UInt32 MapBGBaseY = 1384;

	static constexpr UInt32 MapBGOffsetX = 4;
	static constexpr UInt32 MapBGOffsetY = 0;

	static constexpr UInt32 MapBGWidth = 0;
	static constexpr UInt32 MapBGHeight = 256;




	static constexpr Int32 MapchipAnimeStep = 4;

	// ブロック数
	static constexpr UInt32 MapchipBlockNumX = 16;
	static constexpr UInt32 MapchipBlockNumY = 16;
	static constexpr UInt32 MapchipBlockNum = MapchipBlockNumX * MapchipBlockNumY;

	// ブロックサイズ
	static constexpr UInt32 MapchipBlockSizeX = 16;
	static constexpr UInt32 MapchipBlockSizeY = 16;

	static constexpr UInt32 SNMapchipCodeMask = 0x00FF;
	static constexpr UInt32 SNMapchipResIDMask = 0xFF00;
	static constexpr UInt32 SNMapchipResIDSihit = 8;

	// ブロックオフセット
	static constexpr SNRect MapchipOffset = { 0, 0, 16, 16 };

	// 中心オフセット
	static constexpr SNPoint MapchipCenterOffset = { 8,  4 };
	
	// 底面中心オフセット
	static constexpr SNPoint MapchipBottomCenterOffset = { 8,  12 };

	// ストライドX
	static constexpr SNPoint MapchipStrideX = { 8,  4 };

	// ストライドY
	static constexpr SNPoint MapchipStrideY = { -8, 4 };

	// ストライドZ
	static constexpr SNPoint MapchipStrideZ = { 0, -8 };

	// GUIブロック
	static constexpr UInt16 FocusCode = 0x0001;		// フォーカス
	static constexpr UInt16 SelectedCode = 0x0002;	// 選択
	static constexpr UInt16 GridCode = 0x0003;		// グリッド
	

	struct ChipInfo
	{
		UInt16 Code;
		UInt8 Alpha;
	};

	// 影ブロック 
	static constexpr ChipInfo ShadowCode[SNWorldShadowDirNum] =
	{
		{0x0010, 26},
		{0x0011, 13},
		{0x0010, 26},
		{0x0011, 26},
		{0x0010, 52},
		{0x0011, 52},
		{0x0010, 78},
		{0x0011, 78},
		{0x0012, 78},
		{0x0013, 78},
		{0x0014, 78},
		{0x0015, 78},
		{0x0016, 78},
		{0x0017, 78},
	};


	// 境界ブロック
	static constexpr ChipInfo BorderCode[SNWorldGroundBorderDirNum] =
	{
		{0x0000,   0},
		{0x0004, 128},
		{0x0005, 128},
		{0x0006,  52},
		{0x0007,  52},
		{0x0008, 128},
		{0x0009, 128},
		{0x000A, 128},
	};


	// マップチップデータ
	struct SNMapchipData
	{
		UInt16			Code[MapchipAnimeStep];
		Boolean			Visible;
		Boolean			Collision;
		Boolean			Light;
		Boolean			Shadow;
		Float32			MoveScale;
		Float32			JumpScale;
		Float32			FallScale;
	};

	// マップチップコード
	enum SNMapchipCode
	{
		SNMapchipBlank,
		SNMapchipNum = 115
	};

	// マップチップデータ
	static constexpr SNMapchipData Data[SNMapchipNum] =
	{
{0x0000,0x0000,0x0000,0x0000,false,false,false,false,0.10f,0.00f,1.00f}, // Blank
{0x0020,0x0020,0x0020,0x0020,true,true,false,true,0.30f,1.00f,0.00f}, // 草原1
{0x0021,0x0021,0x0021,0x0021,true,true,false,true,0.30f,1.00f,0.00f}, // 草原2
{0x0022,0x0022,0x0022,0x0022,true,true,false,true,0.30f,1.00f,0.00f}, // 土
{0x0023,0x0023,0x0023,0x0023,true,true,false,true,0.25f,0.90f,0.00f}, // 雪原
{0x0024,0x0024,0x0024,0x0024,true,true,false,true,0.25f,0.90f,0.00f}, // 湿地
{0x0025,0x0025,0x0025,0x0025,true,true,false,true,0.25f,0.90f,0.00f}, // 砂地
{0x004B,0x004B,0x004B,0x004B,true,true,false,true,0.30f,1.00f,0.00f}, // 岩
{0x005B,0x005B,0x005B,0x005B,true,true,false,true,0.30f,1.00f,0.00f}, // 土灰
{0x005C,0x005C,0x005C,0x005C,true,true,false,true,0.30f,1.00f,0.00f}, // 土黒
{0x005D,0x005D,0x005D,0x005D,true,true,false,true,0.30f,1.00f,0.00f}, // 土黄
{0x005E,0x005E,0x005E,0x005E,true,true,false,true,0.30f,1.00f,0.00f}, // 土紫
{0x005F,0x005F,0x005F,0x005F,true,true,false,true,0.30f,1.00f,0.00f}, // 土赤
{0x0026,0x0026,0x0026,0x0026,true,true,false,true,0.30f,1.00f,0.00f}, // 石材ブロック
{0x0027,0x0027,0x0027,0x0027,true,true,false,true,0.30f,1.00f,0.00f}, // 木材ブロック
{0x0028,0x0028,0x0028,0x0028,true,true,false,true,0.30f,1.00f,0.00f}, // 石垣白
{0x0029,0x0029,0x0029,0x0029,true,true,false,true,0.30f,1.00f,0.00f}, // 石垣赤
{0x002A,0x002A,0x002A,0x002A,true,true,false,true,0.30f,1.00f,0.00f}, // 原木縦
{0x002B,0x002B,0x002B,0x002B,true,true,false,true,0.30f,1.00f,0.00f}, // 原木右
{0x002C,0x002C,0x002C,0x002C,true,true,false,true,0.30f,1.00f,0.00f}, // 原木左
{0x002D,0x002D,0x002D,0x002D,true,true,false,true,0.25f,0.90f,0.00f}, // 葉
{0x002E,0x002E,0x002E,0x002E,true,true,false,true,0.25f,0.90f,0.00f}, // 花
{0x002F,0x002F,0x002F,0x002F,true,true,false,true,0.25f,0.90f,0.00f}, // 桜
{0x0030,0x0031,0x0032,0x0033,true,false,false,true,0.20f,0.40f,0.20f}, // 海
{0x0034,0x0035,0x0036,0x0037,true,false,false,true,0.20f,0.40f,0.20f}, // 深海
{0x0038,0x0039,0x003A,0x003B,true,false,false,true,0.20f,0.40f,0.20f}, // マグマ
{0x003C,0x003D,0x003E,0x003F,true,false,false,true,0.20f,0.40f,0.20f}, // 毒沼
{0x0040,0x0040,0x0040,0x0040,true,true,false,true,0.30f,1.00f,0.00f}, // レンガ白
{0x0041,0x0041,0x0041,0x0041,true,true,false,true,0.30f,1.00f,0.00f}, // レンガ茶
{0x0042,0x0042,0x0042,0x0042,true,true,false,true,0.30f,1.00f,0.00f}, // レンガ赤
{0x0043,0x0043,0x0043,0x0043,true,true,false,true,0.30f,1.00f,0.00f}, // レンガ青
{0x0044,0x0044,0x0044,0x0044,true,true,false,true,0.30f,1.00f,0.00f}, // レンガ黒
{0x0054,0x0054,0x0054,0x0054,true,true,false,true,0.30f,1.00f,0.00f}, // レンガ紫
{0x0055,0x0055,0x0055,0x0055,true,true,false,true,0.30f,1.00f,0.00f}, // レンガ緑
{0x0056,0x0056,0x0056,0x0056,true,true,false,true,0.30f,1.00f,0.00f}, // レンガ黄
{0x0045,0x0045,0x0045,0x0045,true,true,false,true,0.30f,1.00f,0.00f}, // 木材ブロック横
{0x0046,0x0046,0x0046,0x0046,true,true,false,true,0.30f,1.00f,0.00f}, // 木材ブロック縦
{0x0047,0x0047,0x0047,0x0047,true,true,false,true,0.30f,1.00f,0.00f}, // 飾り石柱
{0x0048,0x0048,0x0048,0x0048,true,true,false,true,0.30f,1.00f,0.00f}, // クリスタル
{0x0049,0x0049,0x0049,0x0049,true,true,false,false,0.30f,1.00f,0.00f}, // ガラス左
{0x004A,0x004A,0x004A,0x004A,true,true,false,false,0.30f,1.00f,0.00f}, // ガラス右
{0x004C,0x004C,0x004C,0x004C,true,true,false,true,0.30f,1.00f,0.00f}, // 看板：宿
{0x004D,0x004D,0x004D,0x004D,true,true,false,true,0.30f,1.00f,0.00f}, // 看板：武具
{0x004E,0x004E,0x004E,0x004E,true,true,false,true,0.30f,1.00f,0.00f}, // 看板：酒場
{0x004F,0x004F,0x004F,0x004F,true,true,false,true,0.30f,1.00f,0.00f}, // 看板：道具
{0x0050,0x0050,0x0050,0x0050,true,true,false,true,0.30f,1.00f,0.00f}, // 布白
{0x0051,0x0051,0x0051,0x0051,true,true,false,true,0.30f,1.00f,0.00f}, // 布ベージュ
{0x0052,0x0052,0x0052,0x0052,true,true,false,true,0.30f,1.00f,0.00f}, // 布黒
{0x0053,0x0053,0x0053,0x0053,true,true,false,true,0.30f,1.00f,0.00f}, // 布茶
{0x0060,0x0061,0x0060,0x0062,true,true,true,false,0.30f,1.00f,0.00f}, // ライト
{0x0063,0x0064,0x0063,0x0065,true,false,true,false,0.10f,0.00f,1.00f}, // 炎
{0x0070,0x0070,0x0070,0x0070,true,true,false,true,0.30f,1.00f,0.00f}, // 絨毯赤左上
{0x0071,0x0071,0x0071,0x0071,true,true,false,true,0.30f,1.00f,0.00f}, // 絨毯赤左
{0x0072,0x0072,0x0072,0x0072,true,true,false,true,0.30f,1.00f,0.00f}, // 絨毯赤左下
{0x0080,0x0080,0x0080,0x0080,true,true,false,true,0.30f,1.00f,0.00f}, // 絨毯赤上
{0x0081,0x0081,0x0081,0x0081,true,true,false,true,0.30f,1.00f,0.00f}, // 絨毯赤中央
{0x0082,0x0082,0x0082,0x0082,true,true,false,true,0.30f,1.00f,0.00f}, // 絨毯赤下
{0x0090,0x0090,0x0090,0x0090,true,true,false,true,0.30f,1.00f,0.00f}, // 絨毯赤右上
{0x0091,0x0091,0x0091,0x0091,true,true,false,true,0.30f,1.00f,0.00f}, // 絨毯赤右
{0x0092,0x0092,0x0092,0x0092,true,true,false,true,0.30f,1.00f,0.00f}, // 絨毯赤右下
{0x0073,0x0073,0x0073,0x0073,true,true,false,true,0.30f,1.00f,0.00f}, // 棚左
{0x0076,0x0076,0x0076,0x0076,true,true,false,true,0.30f,1.00f,0.00f}, // 棚右
{0x0083,0x0083,0x0083,0x0083,true,true,false,true,0.30f,1.00f,0.00f}, // 本棚左
{0x0086,0x0086,0x0086,0x0086,true,true,false,true,0.30f,1.00f,0.00f}, // 本棚右
{0x0093,0x0093,0x0093,0x0093,true,true,false,true,0.30f,1.00f,0.00f}, // 引き出し左
{0x0096,0x0096,0x0096,0x0096,true,true,false,true,0.30f,1.00f,0.00f}, // 引き出し右
{0x0074,0x0074,0x0074,0x0074,true,true,false,true,0.30f,1.00f,0.00f}, // 長棚左左
{0x0084,0x0084,0x0084,0x0084,true,true,false,true,0.30f,1.00f,0.00f}, // 長棚左中央
{0x0094,0x0094,0x0094,0x0094,true,true,false,true,0.30f,1.00f,0.00f}, // 長棚左右
{0x0077,0x0077,0x0077,0x0077,true,true,false,true,0.30f,1.00f,0.00f}, // 長棚右左
{0x0087,0x0087,0x0087,0x0087,true,true,false,true,0.30f,1.00f,0.00f}, // 長棚右中央
{0x0097,0x0097,0x0097,0x0097,true,true,false,true,0.30f,1.00f,0.00f}, // 長棚右右
{0x0075,0x0075,0x0075,0x0075,true,true,false,true,0.30f,1.00f,0.00f}, // チェスト左左
{0x0085,0x0085,0x0085,0x0085,true,true,false,true,0.30f,1.00f,0.00f}, // チェスト左中央
{0x0095,0x0095,0x0095,0x0095,true,true,false,true,0.30f,1.00f,0.00f}, // チェスト左右
{0x0078,0x0078,0x0078,0x0078,true,true,false,true,0.30f,1.00f,0.00f}, // チェスト左左
{0x0088,0x0088,0x0088,0x0088,true,true,false,true,0.30f,1.00f,0.00f}, // チェスト左中央
{0x0098,0x0098,0x0098,0x0098,true,true,false,true,0.30f,1.00f,0.00f}, // チェスト左右
{0x0059,0x0059,0x0059,0x0059,true,true,false,true,0.25f,0.90f,0.00f}, // 雪
{0x0057,0x0057,0x0057,0x0057,true,true,false,true,0.25f,0.90f,0.00f}, // 木材ブロック横雪
{0x0058,0x0058,0x0058,0x0058,true,true,false,true,0.25f,0.90f,0.00f}, // 木材ブロック縦雪
{0x005A,0x005A,0x005A,0x005A,true,true,false,true,0.25f,0.90f,0.00f}, // 葉雪
{0x006F,0x006F,0x006F,0x006F,true,true,false,true,0.25f,0.90f,0.00f}, // 岩雪
{0x0066,0x0066,0x0066,0x0066,true,true,false,true,0.25f,0.90f,0.00f}, // 原木縦雪
{0x0067,0x0067,0x0067,0x0067,true,true,false,true,0.25f,0.90f,0.00f}, // 原木右雪
{0x0068,0x0068,0x0068,0x0068,true,true,false,true,0.25f,0.90f,0.00f}, // 原木左雪
{0x006E,0x006E,0x006E,0x006E,true,true,false,true,0.25f,0.90f,0.00f}, // 柱雪
{0x0069,0x0069,0x0069,0x0069,true,true,false,true,0.25f,0.90f,0.00f}, // レンガ白雪
{0x006A,0x006A,0x006A,0x006A,true,true,false,true,0.25f,0.90f,0.00f}, // レンガ茶雪
{0x006B,0x006B,0x006B,0x006B,true,true,false,true,0.25f,0.90f,0.00f}, // レンガ赤雪
{0x006C,0x006C,0x006C,0x006C,true,true,false,true,0.25f,0.90f,0.00f}, // レンガ青雪
{0x006D,0x006D,0x006D,0x006D,true,true,false,true,0.25f,0.90f,0.00f}, // レンガ黒雪
{0x0079,0x0079,0x0079,0x0079,true,true,false,true,0.25f,0.90f,0.00f}, // レンガ紫雪
{0x007A,0x007A,0x007A,0x007A,true,true,false,true,0.25f,0.90f,0.00f}, // レンガ緑雪
{0x007B,0x007B,0x007B,0x007B,true,true,false,true,0.25f,0.90f,0.00f}, // レンガ黄雪
{0x007C,0x007C,0x007C,0x007C,true,true,false,true,0.25f,0.90f,0.00f}, // 看板：宿雪
{0x007D,0x007D,0x007D,0x007D,true,true,false,true,0.25f,0.90f,0.00f}, // 看板：武具雪
{0x007E,0x007E,0x007E,0x007E,true,true,false,true,0.25f,0.90f,0.00f}, // 看板：酒場雪
{0x007F,0x007F,0x007F,0x007F,true,true,false,true,0.25f,0.90f,0.00f}, // 看板：道具雪
{0x0089,0x0089,0x0089,0x0089,true,true,false,true,0.30f,1.00f,0.00f}, // 鉱石
{0x008A,0x008A,0x008A,0x008A,true,true,false,true,0.30f,1.00f,0.00f}, // 鉱石　鉄
{0x008B,0x008B,0x008B,0x008B,true,true,false,true,0.30f,1.00f,0.00f}, // 鉱石　銅
{0x008C,0x008C,0x008C,0x008C,true,true,false,true,0.30f,1.00f,0.00f}, // 鉱石　魔
{0x008D,0x008D,0x008D,0x008D,true,true,false,true,0.30f,1.00f,0.00f}, // 鉱石　銀
{0x008E,0x008E,0x008E,0x008E,true,true,false,true,0.30f,1.00f,0.00f}, // 鉱石　金
{0x0099,0x0099,0x0099,0x0099,true,true,false,true,0.30f,1.00f,0.00f}, // ブロック　白
{0x009A,0x009A,0x009A,0x009A,true,true,false,true,0.30f,1.00f,0.00f}, // ブロック　黒
{0x009B,0x009B,0x009B,0x009B,true,true,false,true,0.30f,1.00f,0.00f}, // ブロック　赤
{0x009C,0x009C,0x009C,0x009C,true,true,false,true,0.30f,1.00f,0.00f}, // ブロック　緑
{0x009D,0x009D,0x009D,0x009D,true,true,false,true,0.30f,1.00f,0.00f}, // ブロック　青
{0x009E,0x009E,0x009E,0x009E,true,true,false,true,0.30f,1.00f,0.00f}, // ブロック　黄
{0x009F,0x009F,0x009F,0x009F,true,true,false,true,0.30f,1.00f,0.00f}, // ブロック　水
{0x008F,0x008F,0x008F,0x008F,true,true,false,true,0.30f,1.00f,0.00f}, // ブロック　紫
{0x00AF,0x00AF,0x00AF,0x00AF,true,true,false,true,0.30f,1.00f,0.00f}, // ブロック　茶
{0x00FF,0x00FF,0x00FF,0x00FF,true,true,false,false,0.30f,1.00f,0.00f }, // バリア
	};
		
			
	static inline Void CodeToRect(UInt16 code, SNRect* out_rect)
	{
		UInt16 res_id = CodeToResID(code);
		UInt16 tmp_code = (code & SNMapchipCodeMask);

		out_rect->PointX = MapchipBaseX + (tmp_code / MapchipBlockNumY) * MapchipBlockSizeX + MapchipOffset.PointX + MapchipOffsetX * res_id;
		out_rect->PointY = MapchipBaseY + (tmp_code % MapchipBlockNumY) * MapchipBlockSizeY + MapchipOffset.PointY + MapchipOffsetY * res_id;
		out_rect->Width  = MapchipOffset.Width;
		out_rect->Height = MapchipOffset.Height;
		
		return;
	};

	static inline UInt16 CodeToResID(UInt16	code)
	{
		return ((code & SNMapchipCodeMask) >> SNMapchipResIDSihit);
	}
};

