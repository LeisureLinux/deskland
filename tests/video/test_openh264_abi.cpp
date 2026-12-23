// SPDX-FileCopyrightText: 2026 Maximilian Kenfenheuer
// SPDX-License-Identifier: Apache-2.0

// Built only where OpenH264's headers are installed (tests/video/meson.build):
// checks at compile time that openh264_abi.hpp matches the installed release.
// To check another release, point pkg-config at its headers.

#include <deskland/video/openh264_abi.hpp>

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <type_traits>
#include <wels/codec_api.h>
#include <wels/codec_app_def.h>
#include <wels/codec_def.h>
#include <wels/codec_ver.h>

namespace abi = deskland::video::openh264::abi;

#define DESKLAND_SAME_FIELD(ours, theirs, field)                                                                        \
    static_assert(offsetof(ours, field) == offsetof(theirs, field), #theirs "::" #field)
#define DESKLAND_SAME_SIZE(ours, theirs) static_assert(sizeof(ours) == sizeof(theirs), #theirs)

// Constants.
static_assert(abi::screen_content_real_time == SCREEN_CONTENT_REAL_TIME);
static_assert(abi::rc_quality_mode == RC_QUALITY_MODE && abi::rc_bitrate_mode == RC_BITRATE_MODE &&
              abi::rc_off_mode == RC_OFF_MODE);
static_assert(abi::constant_id == CONSTANT_ID);
static_assert(abi::sm_single_slice == SM_SINGLE_SLICE && abi::sm_fixedslcnum_slice == SM_FIXEDSLCNUM_SLICE);
static_assert(abi::pro_baseline == PRO_BASELINE);
static_assert(abi::video_format_i420 == videoFormatI420);
static_assert(abi::video_frame_type_invalid == videoFrameTypeInvalid &&
              abi::video_frame_type_idr == videoFrameTypeIDR && abi::video_frame_type_i == videoFrameTypeI &&
              abi::video_frame_type_p == videoFrameTypeP && abi::video_frame_type_skip == videoFrameTypeSkip);
static_assert(abi::cm_result_success == cmResultSuccess);
static_assert(abi::spatial_layer_all == SPATIAL_LAYER_ALL);
static_assert(abi::wels_log_error == WELS_LOG_ERROR && abi::wels_log_warning == WELS_LOG_WARNING);
static_assert(abi::vf_undef == VF_UNDEF && abi::cp_bt709 == CP_BT709 && abi::trc_iec61966_2_1 == TRC_IEC61966_2_1 &&
              abi::cm_bt709 == CM_BT709);
static_assert(abi::option::svc_encode_param_ext == ENCODER_OPTION_SVC_ENCODE_PARAM_EXT);
static_assert(abi::option::bitrate == ENCODER_OPTION_BITRATE);
static_assert(abi::option::max_bitrate == ENCODER_OPTION_MAX_BITRATE);
static_assert(abi::option::trace_level == ENCODER_OPTION_TRACE_LEVEL);
static_assert(abi::option::trace_callback == ENCODER_OPTION_TRACE_CALLBACK);
static_assert(abi::option::get_statistics == ENCODER_OPTION_GET_STATISTICS);
static_assert(abi::max_spatial_layer_num == MAX_SPATIAL_LAYER_NUM);
static_assert(abi::max_layer_num_of_frame == MAX_LAYER_NUM_OF_FRAME);
static_assert(abi::max_slices_num_tmp == MAX_SLICES_NUM_TMP);
static_assert(std::is_same_v<abi::WelsTraceCallback, WelsTraceCallback>);

// Structures the same in every supported release.
DESKLAND_SAME_SIZE(abi::OpenH264Version, OpenH264Version);
DESKLAND_SAME_FIELD(abi::OpenH264Version, OpenH264Version, uMinor);
DESKLAND_SAME_FIELD(abi::OpenH264Version, OpenH264Version, uRevision);

DESKLAND_SAME_SIZE(abi::SSliceArgument, SSliceArgument);
DESKLAND_SAME_FIELD(abi::SSliceArgument, SSliceArgument, uiSliceNum);
DESKLAND_SAME_FIELD(abi::SSliceArgument, SSliceArgument, uiSliceMbNum);
DESKLAND_SAME_FIELD(abi::SSliceArgument, SSliceArgument, uiSliceSizeConstraint);

DESKLAND_SAME_SIZE(abi::SSpatialLayerConfig, SSpatialLayerConfig);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, iVideoWidth);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, iVideoHeight);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, fFrameRate);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, iSpatialBitrate);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, iMaxSpatialBitrate);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, uiProfileIdc);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, uiLevelIdc);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, iDLayerQp);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, sSliceArgument);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, bVideoSignalTypePresent);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, uiVideoFormat);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, bFullRange);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, bColorDescriptionPresent);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, uiColorPrimaries);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, uiTransferCharacteristics);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, uiColorMatrix);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, bAspectRatioPresent);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, eAspectRatio);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, sAspectRatioExtWidth);
DESKLAND_SAME_FIELD(abi::SSpatialLayerConfig, SSpatialLayerConfig, sAspectRatioExtHeight);

DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iUsageType);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iPicWidth);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iPicHeight);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iTargetBitrate);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iRCMode);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, fMaxFrameRate);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iTemporalLayerNum);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iSpatialLayerNum);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, sSpatialLayers);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iComplexityMode);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, uiIntraPeriod);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iNumRefFrame);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, eSpsPpsIdStrategy);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, bPrefixNalAddingCtrl);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, bEnableSSEI);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, bSimulcastAVC);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iPaddingFlag);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iEntropyCodingModeFlag);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, bEnableFrameSkip);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iMaxBitrate);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iMaxQp);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iMinQp);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, uiMaxNalSize);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, bEnableLongTermReference);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iLTRRefNum);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iLtrMarkPeriod);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iMultipleThreadIdc);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, bUseLoadBalancing);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iLoopFilterDisableIdc);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iLoopFilterAlphaC0Offset);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iLoopFilterBetaOffset);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, bEnableDenoise);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, bEnableBackgroundDetection);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, bEnableAdaptiveQuant);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, bEnableFrameCroppingFlag);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, bEnableSceneChangeDetect);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, bIsLosslessLink);

DESKLAND_SAME_FIELD(abi::SSourcePicture, SSourcePicture, iColorFormat);
DESKLAND_SAME_FIELD(abi::SSourcePicture, SSourcePicture, iStride);
DESKLAND_SAME_FIELD(abi::SSourcePicture, SSourcePicture, pData);
DESKLAND_SAME_FIELD(abi::SSourcePicture, SSourcePicture, iPicWidth);
DESKLAND_SAME_FIELD(abi::SSourcePicture, SSourcePicture, iPicHeight);
DESKLAND_SAME_FIELD(abi::SSourcePicture, SSourcePicture, uiTimeStamp);

DESKLAND_SAME_SIZE(abi::SBitrateInfo, SBitrateInfo);
DESKLAND_SAME_FIELD(abi::SBitrateInfo, SBitrateInfo, iBitrate);

DESKLAND_SAME_SIZE(abi::SEncoderStatistics, SEncoderStatistics);
DESKLAND_SAME_FIELD(abi::SEncoderStatistics, SEncoderStatistics, uiAverageFrameQP);
DESKLAND_SAME_FIELD(abi::SEncoderStatistics, SEncoderStatistics, iStatisticsTs);
DESKLAND_SAME_FIELD(abi::SEncoderStatistics, SEncoderStatistics, iLastStatisticsFrameCount);

// Structures that changed between releases.
#if OPENH264_MAJOR == 2 && OPENH264_MINOR >= 3
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, bFixRCOverShoot);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, iIdrBitrateRatio);
#endif

#if OPENH264_MAJOR == 2 && OPENH264_MINOR >= 6
using Layer = abi::SLayerBSInfo26;
DESKLAND_SAME_FIELD(Layer, SLayerBSInfo, rPsnr);
DESKLAND_SAME_SIZE(abi::SEncParamExt, SEncParamExt);
DESKLAND_SAME_FIELD(abi::SEncParamExt, SEncParamExt, bPsnrV);
DESKLAND_SAME_SIZE(abi::SSourcePicture, SSourcePicture);
DESKLAND_SAME_FIELD(abi::SSourcePicture, SSourcePicture, bPsnrV);
#else
using Layer = abi::SLayerBSInfo21;
// The library reads and writes a prefix of the 2.6 layout.
static_assert(sizeof(SEncParamExt) <= sizeof(abi::SEncParamExt));
static_assert(sizeof(SSourcePicture) <= sizeof(abi::SSourcePicture));
#endif

DESKLAND_SAME_SIZE(Layer, SLayerBSInfo);
DESKLAND_SAME_FIELD(Layer, SLayerBSInfo, uiQualityId);
DESKLAND_SAME_FIELD(Layer, SLayerBSInfo, eFrameType);
DESKLAND_SAME_FIELD(Layer, SLayerBSInfo, uiLayerType);
DESKLAND_SAME_FIELD(Layer, SLayerBSInfo, iSubSeqId);
DESKLAND_SAME_FIELD(Layer, SLayerBSInfo, iNalCount);
DESKLAND_SAME_FIELD(Layer, SLayerBSInfo, pNalLengthInByte);
DESKLAND_SAME_FIELD(Layer, SLayerBSInfo, pBsBuf);

using Frame = abi::SFrameBSInfo<Layer>;
DESKLAND_SAME_SIZE(Frame, SFrameBSInfo);
DESKLAND_SAME_FIELD(Frame, SFrameBSInfo, sLayerInfo);
DESKLAND_SAME_FIELD(Frame, SFrameBSInfo, eFrameType);
DESKLAND_SAME_FIELD(Frame, SFrameBSInfo, iFrameSizeInBytes);
DESKLAND_SAME_FIELD(Frame, SFrameBSInfo, uiTimeStamp);

TEST_CASE("openh264_abi.hpp matches the installed OpenH264 headers")
{
    // The checks above run at compile time.
    CAPTURE(OPENH264_MAJOR, OPENH264_MINOR);
    SUCCEED();
}
