#pragma once
#include "SNFrameworkInternal.h"

// システムコンフィグ
// SNConfigの状態によらずいつでもアクセス可能とする
class SNSystemConfig
{
public:
	/////////////////////////////////////////////////////////////////
	// システム関連

	// フレームワークバージョン
	static constexpr UInt32 FrameworkVersion = 0x00000001;

	// アプリケーションID
	static constexpr String ApplicationID = (const String)L"9c8e9666-fd5f-841a-932e-b2635956048e";

	// アプリケーション名
	static constexpr String ApplicationName = (const String)L"TestApplication";

	// アプリケーションバージョン
	static constexpr UInt32 ApplicationVersion = 0x00000001;

	// ユーザーコンフィグファイル名
	static constexpr String ConfigFileName = (const String)L"UserConfiguration.cfg";

	// デバッグ機能有効
	static constexpr Boolean DebugEnable = true;

	// シングルアプリ(false=二重起動防止)
	static constexpr Boolean SingleApp = true;

	// ストップウォッチ履歴数
	static constexpr UInt32 StopWatchHistory = 60;

	// スレッド終了タイムアウト(msec)
	static constexpr Int32 ThreadEndTimeout = 3000;

	// 並行処理最大数
	static constexpr Int32 ParallelProcMax = 4;

	/////////////////////////////////////////////////////////////////
	// リソース
	static constexpr String GraphicPath = (const String)L"Graphics";
	static constexpr String SoundPath = (const String)L"Sound";
	static constexpr String MusicPath = (const String)L"Music";

	/////////////////////////////////////////////////////////////////
	// ユーザーコンフィグ関連

	// コンフィグファイル識別子
	static constexpr Char UserConfigIdentifier[4] = { L'S', L'N', L'C', L'F' };

	// コンフィグファイルバージョン
	static constexpr UInt32 UserConfigVersion = 0x00000001;


	/////////////////////////////////////////////////////////////////
	// グラフィクス関連

	// 画面幅
	static constexpr UInt32 ScreenWidth = 960;

	// 画面高さ
	static constexpr UInt32 ScreenHeight = 540;

	// フレームレート(FPS)
	static constexpr UInt32 FPS = 60;

	// フェード時間(ms)
	static constexpr UInt32 FadeTime = 500;

	// 連続フレームスキップ
	static constexpr UInt32 FrameSkip = 3;

	// 描画最小単位
	static constexpr UInt32 DrawAlign = 4;

	// ビットマップフォントのワークサーフェス数
	static constexpr Int32 BMFontWorkNum = 128;


	/////////////////////////////////////////////////////////////////
	// サウンド関連

	// サウンドスレッドへの最大同時要求数
	static constexpr UInt32 SoundRequestMax = 32;

	// サウンドエフェクトの最大チャンネル数
	static constexpr Int32 SoundEffectMaxCh = 32;

	// PCMフォーマット(変更不可 Frameworkとしてこのフォーマットしか対応していない)
	static constexpr Int32 PCMChannel = 2;
	static constexpr Int32 PCMSampleRate = 44100;
	static constexpr Int32 PCMBitPerSample = 16;

	// フェード時間(ms)
	static constexpr Int32 BGMFadeTime = 500;

	/////////////////////////////////////////////////////////////////
	// 入力デバイス関連

	// 長押し判定時間(ms)
	static constexpr UInt32 KeyLongPressTime = 300;

	// キーリピート時間(ms)
	static constexpr UInt32 KeyRepeatTime = 100;

	// フリック移動量係数 (1/256)
	static constexpr Int32 FlickTraceGain = 140;

	// フリック滑り量係数 (1/256)
	static constexpr Int32 FlickFadeGain = 224;


	/////////////////////////////////////////////////////////////////
	// ストレージ関連

	// ストレージへの最大同時要求数
	static constexpr UInt32 StorageRequestMax = 64;

	// ストレージタイムアウト時間(msec)
	static constexpr Int32 StorageTimeout = 3000;


	/////////////////////////////////////////////////////////////////
	// コーデック関連

	// コーデックへの最大同時要求数
	static constexpr UInt32 CodecRequestMax = 64;

	// コーデックタイムアウト時間(msec)
	static constexpr Int32 CodecTimeout = 1000;

	// デコードメモリブロックサイズ
	static constexpr Int32 DecodeBlockSize = 256 * 1024;

	// デコードメモリブロック数
	static constexpr Int32 DecodeBlockNum = 40;

	// ストリーミングブロックサイズ
	static constexpr Int32 StreamingBlockSize = 16 * 1024;

	// ストリーミングブロック数
	static constexpr Int32 StreamingBlockNum = 4;

	/////////////////////////////////////////////////////////////////
	// GUI関連

	// GUIブロックサイズ
	static constexpr Int32 GUIBlockSize = 16;

	// GUIテキストラベル初期サイズ
	static constexpr UInt32 GUITextLabelLength = 128;

	// GUIボタン反転時間()
	static constexpr Int32 GUIButtonPushTime = 100;

	// ボタンアニメーションインターバル(ms)
	static constexpr Int32 GUIButtonIconAnimeInterval = 500;


	/////////////////////////////////////////////////////////////////
	// ワールド関連

	static constexpr String WorldPath = (const String)L"World";

	// グローバルオブジェクト
	static constexpr Char WorldGlobalObjectFileTag[4] = { L'S', L'N', L'W', L'O' };
	static constexpr String WorldGlobalObjectFileName = (const String)L"GlobalObject.snwo";


	static constexpr String WorldMeshPath = (const String)L"World\\Mesh";

	// 地形データ
	static constexpr Char WorldGroundFileTag[4] = { L'S', L'N', L'W', L'G' };
	static constexpr String WorldGroundFileName = (const String)L"GroundX%04dY%04dZ%04d.snwg";


	// 静的オブジェクト
	static constexpr Char WorldStatObjFileTag[4] = { L'S', L'N', L'W', L'S' };
	static constexpr String WorldStatObjFileName = (const String)L"SObjX%04dY%04dZ%04d.snws";

	// 動的オブジェクト
	static constexpr Char WorldActiveObjFileTag[4] = { L'S', L'N', L'W', L'A' };
	static constexpr String WorldActiveObjFileName = (const String)L"AObjX%04dY%04dZ%04d.snwa";


	// 周辺空間サイズ(半径)
	static constexpr Int32 WorldNearbySpaceSizeH = 74;
	static constexpr Int32 WorldNearbySpaceSizeV = 36;

	// 地形アニメインターバル
	static constexpr Int32 GroundAnimeInterval = 500;

	// 影投影オブジェクトの検索範囲
	static constexpr Int32 GroundPShadowSearchRange = 12;

	// 光源オブジェクトの検索範囲
	static constexpr Int32 GroundLightSearchRange = 6;

	// 地形エフェクト除外範囲
	static constexpr Int32 GroundEffectOutRangeH = 12;
	static constexpr Int32 GroundEffectOutRangeV = 12;

	// 周辺空間除外範囲
	static constexpr Int32 NearbySpaceOutRangeH = 12;
	static constexpr Int32 NearbySpaceOutRangeV = 12;



};
