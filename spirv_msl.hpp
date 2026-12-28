/*
 * Copyright 2016-2021 The Brenwill Workshop Ltd.
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
// Modified by distal-eng (AI-generated), 2026. Licensed under Apache-2.0; see NOTICE.

/*
 * At your option, you may choose to accept this material under either:
 *  1. The Apache License, Version 2.0, found at <http://www.apache.org/licenses/LICENSE-2.0>, or
 *  2. The MIT License, found at <http://opensource.org/licenses/MIT>.
 */

#ifndef SPIRV_CROSS_MSL_HPP
#define SPIRV_CROSS_MSL_HPP

#include "spirv_glsl.hpp"
#include <map>
#include <set>
#include <stddef.h>
#include <unordered_map>
#include <unordered_set>

namespace SPIRV_CROSS_NAMESPACE
{
using namespace SPIRV_CROSS_SPV_HEADER_NAMESPACE;

// Indicates the format of a shader interface variable. Currently limited to specifying
// if the input is an 8-bit unsigned integer, 16-bit unsigned integer, or
// some other format.
enum MSLShaderVariableFormat
{
	MSL_SHADER_VARIABLE_FORMAT_OTHER = 0,
	MSL_SHADER_VARIABLE_FORMAT_UINT8 = 1,
	MSL_SHADER_VARIABLE_FORMAT_ANY8 = MSL_SHADER_VARIABLE_FORMAT_UINT8,
	MSL_SHADER_VARIABLE_FORMAT_UINT16 = 2,
	MSL_SHADER_VARIABLE_FORMAT_ANY16 = 3,
	MSL_SHADER_VARIABLE_FORMAT_ANY32 = 4,
	MSL_SHADER_VARIABLE_FORMAT_ANY64 = 5,

	// Deprecated aliases.
	MSL_VERTEX_FORMAT_OTHER = MSL_SHADER_VARIABLE_FORMAT_OTHER,
	MSL_VERTEX_FORMAT_UINT8 = MSL_SHADER_VARIABLE_FORMAT_UINT8,
	MSL_VERTEX_FORMAT_UINT16 = MSL_SHADER_VARIABLE_FORMAT_UINT16,
	MSL_SHADER_INPUT_FORMAT_OTHER = MSL_SHADER_VARIABLE_FORMAT_OTHER,
	MSL_SHADER_INPUT_FORMAT_UINT8 = MSL_SHADER_VARIABLE_FORMAT_UINT8,
	MSL_SHADER_INPUT_FORMAT_UINT16 = MSL_SHADER_VARIABLE_FORMAT_UINT16,
	MSL_SHADER_INPUT_FORMAT_ANY16 = MSL_SHADER_VARIABLE_FORMAT_ANY16,
	MSL_SHADER_INPUT_FORMAT_ANY32 = MSL_SHADER_VARIABLE_FORMAT_ANY32,

	MSL_SHADER_VARIABLE_FORMAT_INT_MAX = 0x7fffffff
};

// Indicates the rate at which a variable changes value, one of: per-vertex,
// per-primitive, or per-patch.
enum MSLShaderVariableRate
{
	MSL_SHADER_VARIABLE_RATE_PER_VERTEX = 0,
	MSL_SHADER_VARIABLE_RATE_PER_PRIMITIVE = 1,
	MSL_SHADER_VARIABLE_RATE_PER_PATCH = 2,

	MSL_SHADER_VARIABLE_RATE_INT_MAX = 0x7fffffff,
};

// Defines MSL characteristics of a shader interface variable at a particular location.
// After compilation, it is possible to query whether or not this location was used.
// If vecsize is nonzero, it must be greater than or equal to the vecsize declared in the shader,
// or behavior is undefined.
struct MSLShaderInterfaceVariable
{
	uint32_t location = 0;
	uint32_t component = 0;
	MSLShaderVariableFormat format = MSL_SHADER_VARIABLE_FORMAT_OTHER;
	BuiltIn builtin = BuiltInMax;
	uint32_t vecsize = 0;
	MSLShaderVariableRate rate = MSL_SHADER_VARIABLE_RATE_PER_VERTEX;
	// Exact Metal C++ byte footprint/alignment for wholly-unwritten composite
	// (Struct / Array / Matrix / EmptyStruct1B) Feeder VS outputs synthesized at :7585 (`Al` in
	// {1, 2, 4, 8, 16, 32}, `Sz % Al == 0` -> `spvUnsafeArray<T_Al, Sz / Al>`). 0 = non-composite.
	uint32_t composite_byte_size = 0;
	uint32_t composite_byte_align = 0;
};

// Matches the binding index of a MSL resource for a binding within a descriptor set.
// Taken together, the stage, desc_set and binding combine to form a reference to a resource
// descriptor used in a particular shading stage. The count field indicates the number of
// resources consumed by this binding, if the binding represents an array of resources.
// If the resource array is a run-time-sized array, which are legal in GLSL or SPIR-V, this value
// will be used to declare the array size in MSL, which does not support run-time-sized arrays.
// If pad_argument_buffer_resources is enabled, the base_type and count values are used to
// specify the base type and array size of the resource in the argument buffer, if that resource
// is not defined and used by the shader. With pad_argument_buffer_resources enabled, this
// information will be used to pad the argument buffer structure, in order to align that
// structure consistently for all uses, across all shaders, of the descriptor set represented
// by the arugment buffer. If pad_argument_buffer_resources is disabled, base_type does not
// need to be populated, and if the resource is also not a run-time sized array, the count
// field does not need to be populated.
// If using MSL 2.0 argument buffers, the descriptor set is not marked as a discrete descriptor set,
// and (for iOS only) the resource is not a storage image (sampled != 2), the binding reference we
// remap to will become an [[id(N)]] attribute within the "descriptor set" argument buffer structure.
// For resources which are bound in the "classic" MSL 1.0 way or discrete descriptors, the remap will
// become a [[buffer(N)]], [[texture(N)]] or [[sampler(N)]] depending on the resource types used.
struct MSLResourceBinding
{
	ExecutionModel stage = ExecutionModelMax;
	SPIRType::BaseType basetype = SPIRType::Unknown;
	uint32_t desc_set = 0;
	uint32_t binding = 0;
	uint32_t count = 0;
	uint32_t msl_buffer = 0;
	uint32_t msl_texture = 0;
	uint32_t msl_sampler = 0;
};

enum MSLSamplerCoord
{
	MSL_SAMPLER_COORD_NORMALIZED = 0,
	MSL_SAMPLER_COORD_PIXEL = 1,
	MSL_SAMPLER_INT_MAX = 0x7fffffff
};

enum MSLSamplerFilter
{
	MSL_SAMPLER_FILTER_NEAREST = 0,
	MSL_SAMPLER_FILTER_LINEAR = 1,
	MSL_SAMPLER_FILTER_INT_MAX = 0x7fffffff
};

enum MSLSamplerMipFilter
{
	MSL_SAMPLER_MIP_FILTER_NONE = 0,
	MSL_SAMPLER_MIP_FILTER_NEAREST = 1,
	MSL_SAMPLER_MIP_FILTER_LINEAR = 2,
	MSL_SAMPLER_MIP_FILTER_INT_MAX = 0x7fffffff
};

enum MSLSamplerAddress
{
	MSL_SAMPLER_ADDRESS_CLAMP_TO_ZERO = 0,
	MSL_SAMPLER_ADDRESS_CLAMP_TO_EDGE = 1,
	MSL_SAMPLER_ADDRESS_CLAMP_TO_BORDER = 2,
	MSL_SAMPLER_ADDRESS_REPEAT = 3,
	MSL_SAMPLER_ADDRESS_MIRRORED_REPEAT = 4,
	MSL_SAMPLER_ADDRESS_INT_MAX = 0x7fffffff
};

enum MSLSamplerCompareFunc
{
	MSL_SAMPLER_COMPARE_FUNC_NEVER = 0,
	MSL_SAMPLER_COMPARE_FUNC_LESS = 1,
	MSL_SAMPLER_COMPARE_FUNC_LESS_EQUAL = 2,
	MSL_SAMPLER_COMPARE_FUNC_GREATER = 3,
	MSL_SAMPLER_COMPARE_FUNC_GREATER_EQUAL = 4,
	MSL_SAMPLER_COMPARE_FUNC_EQUAL = 5,
	MSL_SAMPLER_COMPARE_FUNC_NOT_EQUAL = 6,
	MSL_SAMPLER_COMPARE_FUNC_ALWAYS = 7,
	MSL_SAMPLER_COMPARE_FUNC_INT_MAX = 0x7fffffff
};

enum MSLSamplerBorderColor
{
	MSL_SAMPLER_BORDER_COLOR_TRANSPARENT_BLACK = 0,
	MSL_SAMPLER_BORDER_COLOR_OPAQUE_BLACK = 1,
	MSL_SAMPLER_BORDER_COLOR_OPAQUE_WHITE = 2,
	MSL_SAMPLER_BORDER_COLOR_INT_MAX = 0x7fffffff
};

enum MSLFormatResolution
{
	MSL_FORMAT_RESOLUTION_444 = 0,
	MSL_FORMAT_RESOLUTION_422,
	MSL_FORMAT_RESOLUTION_420,
	MSL_FORMAT_RESOLUTION_INT_MAX = 0x7fffffff
};

enum MSLChromaLocation
{
	MSL_CHROMA_LOCATION_COSITED_EVEN = 0,
	MSL_CHROMA_LOCATION_MIDPOINT,
	MSL_CHROMA_LOCATION_INT_MAX = 0x7fffffff
};

enum MSLComponentSwizzle
{
	MSL_COMPONENT_SWIZZLE_IDENTITY = 0,
	MSL_COMPONENT_SWIZZLE_ZERO,
	MSL_COMPONENT_SWIZZLE_ONE,
	MSL_COMPONENT_SWIZZLE_R,
	MSL_COMPONENT_SWIZZLE_G,
	MSL_COMPONENT_SWIZZLE_B,
	MSL_COMPONENT_SWIZZLE_A,
	MSL_COMPONENT_SWIZZLE_INT_MAX = 0x7fffffff
};

enum MSLSamplerYCbCrModelConversion
{
	MSL_SAMPLER_YCBCR_MODEL_CONVERSION_RGB_IDENTITY = 0,
	MSL_SAMPLER_YCBCR_MODEL_CONVERSION_YCBCR_IDENTITY,
	MSL_SAMPLER_YCBCR_MODEL_CONVERSION_YCBCR_BT_709,
	MSL_SAMPLER_YCBCR_MODEL_CONVERSION_YCBCR_BT_601,
	MSL_SAMPLER_YCBCR_MODEL_CONVERSION_YCBCR_BT_2020,
	MSL_SAMPLER_YCBCR_MODEL_CONVERSION_INT_MAX = 0x7fffffff
};

enum MSLSamplerYCbCrRange
{
	MSL_SAMPLER_YCBCR_RANGE_ITU_FULL = 0,
	MSL_SAMPLER_YCBCR_RANGE_ITU_NARROW,
	MSL_SAMPLER_YCBCR_RANGE_INT_MAX = 0x7fffffff
};

struct MSLConstexprSampler
{
	MSLSamplerCoord coord = MSL_SAMPLER_COORD_NORMALIZED;
	MSLSamplerFilter min_filter = MSL_SAMPLER_FILTER_NEAREST;
	MSLSamplerFilter mag_filter = MSL_SAMPLER_FILTER_NEAREST;
	MSLSamplerMipFilter mip_filter = MSL_SAMPLER_MIP_FILTER_NONE;
	MSLSamplerAddress s_address = MSL_SAMPLER_ADDRESS_CLAMP_TO_EDGE;
	MSLSamplerAddress t_address = MSL_SAMPLER_ADDRESS_CLAMP_TO_EDGE;
	MSLSamplerAddress r_address = MSL_SAMPLER_ADDRESS_CLAMP_TO_EDGE;
	MSLSamplerCompareFunc compare_func = MSL_SAMPLER_COMPARE_FUNC_NEVER;
	MSLSamplerBorderColor border_color = MSL_SAMPLER_BORDER_COLOR_TRANSPARENT_BLACK;
	float lod_clamp_min = 0.0f;
	float lod_clamp_max = 1000.0f;
	int max_anisotropy = 1;

	// Sampler Y'CbCr conversion parameters
	uint32_t planes = 0;
	MSLFormatResolution resolution = MSL_FORMAT_RESOLUTION_444;
	MSLSamplerFilter chroma_filter = MSL_SAMPLER_FILTER_NEAREST;
	MSLChromaLocation x_chroma_offset = MSL_CHROMA_LOCATION_COSITED_EVEN;
	MSLChromaLocation y_chroma_offset = MSL_CHROMA_LOCATION_COSITED_EVEN;
	MSLComponentSwizzle swizzle[4]; // IDENTITY, IDENTITY, IDENTITY, IDENTITY
	MSLSamplerYCbCrModelConversion ycbcr_model = MSL_SAMPLER_YCBCR_MODEL_CONVERSION_RGB_IDENTITY;
	MSLSamplerYCbCrRange ycbcr_range = MSL_SAMPLER_YCBCR_RANGE_ITU_FULL;
	uint32_t bpc = 8;

	bool compare_enable = false;
	bool lod_clamp_enable = false;
	bool anisotropy_enable = false;
	bool ycbcr_conversion_enable = false;

	MSLConstexprSampler()
	{
		for (uint32_t i = 0; i < 4; i++)
			swizzle[i] = MSL_COMPONENT_SWIZZLE_IDENTITY;
	}
	bool swizzle_is_identity() const
	{
		return (swizzle[0] == MSL_COMPONENT_SWIZZLE_IDENTITY && swizzle[1] == MSL_COMPONENT_SWIZZLE_IDENTITY &&
		        swizzle[2] == MSL_COMPONENT_SWIZZLE_IDENTITY && swizzle[3] == MSL_COMPONENT_SWIZZLE_IDENTITY);
	}
	bool swizzle_has_one_or_zero() const
	{
		return (swizzle[0] == MSL_COMPONENT_SWIZZLE_ZERO || swizzle[0] == MSL_COMPONENT_SWIZZLE_ONE ||
		        swizzle[1] == MSL_COMPONENT_SWIZZLE_ZERO || swizzle[1] == MSL_COMPONENT_SWIZZLE_ONE ||
		        swizzle[2] == MSL_COMPONENT_SWIZZLE_ZERO || swizzle[2] == MSL_COMPONENT_SWIZZLE_ONE ||
		        swizzle[3] == MSL_COMPONENT_SWIZZLE_ZERO || swizzle[3] == MSL_COMPONENT_SWIZZLE_ONE);
	}
};

// Special constant used in a MSLResourceBinding desc_set
// element to indicate the bindings for the push constants.
// Kinda deprecated. Just use ResourceBindingPushConstant{DescriptorSet,Binding} directly.
static const uint32_t kPushConstDescSet = ResourceBindingPushConstantDescriptorSet;

// Special constant used in a MSLResourceBinding binding
// element to indicate the bindings for the push constants.
// Kinda deprecated. Just use ResourceBindingPushConstant{DescriptorSet,Binding} directly.
static const uint32_t kPushConstBinding = ResourceBindingPushConstantBinding;

// Special constant used in a MSLResourceBinding binding
// element to indicate the buffer binding for swizzle buffers.
static const uint32_t kSwizzleBufferBinding = ~(1u);

// Special constant used in a MSLResourceBinding binding
// element to indicate the buffer binding for buffer size buffers to support OpArrayLength.
static const uint32_t kBufferSizeBufferBinding = ~(2u);

// Special constant used in a MSLResourceBinding binding
// element to indicate the buffer binding used for the argument buffer itself.
// This buffer binding should be kept as small as possible as all automatic bindings for buffers
// will start at max(kArgumentBufferBinding) + 1.
static const uint32_t kArgumentBufferBinding = ~(3u);

// Special constant used as the pseudo descriptor set / binding of the
// VERTEX-INPUT BOUNDS table (Options::vertex_bounds_buffer_index).  It never matches a real
// Vulkan set, exactly like kSwizzleBufferBinding and kBufferSizeBufferBinding above.
static const uint32_t kVertexBoundsBufferBinding = ~(4u);

// Special constant used as the pseudo descriptor set for the
// device-resident 128B zero fallback buffer (Options::robust_zero_buffer_index).
static const uint32_t kRobustZeroBufferBinding = ~(8u);

static const uint32_t kMaxArgumentBuffers = 8;

// The [[function_constant]] index gating the mesh slab-dispatch payload
// argument (Options::mesh_slab_dispatch). The caller specializes the mesh function with this
// constant true for the slab companion PSO, and leaves it undefined/false for the plain PSO.
// A module spec constant with this SpecId throws at compile (index collision).
static const uint32_t kMeshSlabFunctionConstantID = 65500;

// Special constant used in a MSLResourceBinding binding
// element to indicate the argument buffer id of a set's sampler records array (see add_dynamic_sampler_record()).
static const uint32_t kSamplerRecordsBufferBinding = ~(4u);

// Decompiles SPIR-V to Metal Shading Language
class CompilerMSL : public CompilerGLSL
{
public:
	// Options for compiling to Metal Shading Language
	struct Options
	{
		typedef enum
		{
			iOS = 0,
			macOS = 1
		} Platform;

		Platform platform = macOS;
		uint32_t msl_version = make_msl_version(1, 2);
		uint32_t texel_buffer_texture_width = 4096; // Width of 2D Metal textures used as 1D texel buffers
		uint32_t r32ui_linear_texture_alignment = 4;
		uint32_t r32ui_alignment_constant_id = 65535;
		uint32_t swizzle_buffer_index = 30;
		uint32_t indirect_params_buffer_index = 29;
		uint32_t shader_output_buffer_index = 28;
		uint32_t shader_patch_output_buffer_index = 27;
		uint32_t shader_tess_factor_buffer_index = 26;
		uint32_t buffer_size_buffer_index = 25;
		uint32_t view_mask_buffer_index = 24;
		uint32_t dynamic_offsets_buffer_index = 23;
		uint32_t shader_input_buffer_index = 22;
		uint32_t shader_index_buffer_index = 21;
		uint32_t shader_patch_input_buffer_index = 20;
        uint32_t draw_id_buffer_index = 19;
		uint32_t reversed_depth_viewport_buffer_index = 18;
		// Slot 17 was the instance-SBT-offsets buffer index (the implicit
		// `constant ulong&` table-address argument of non-RT stages using
		// OpRayQueryGetIntersectionInstanceShaderBindingTableRecordOffsetKHR). Removed by
		// Phase 3 of the inline AS header: the per-instance SBT
		// offset table now lives at +16 inside the acceleration structure's own range, and
		// every ray query carries the TLAS device address it was initialized with in a
		// per-query shadow, so no implicit argument exists in any stage.
		uint32_t shader_input_wg_index = 0;
		uint32_t device_index = 0;
		uint32_t enable_frag_output_mask = 0xffffffff;
		// Metal doesn't allow setting a fixed sample mask directly in the pipeline.
		// We can evade this restriction by ANDing the internal sample_mask output
		// of the shader with the additional fixed sample mask.
		uint32_t additional_fixed_sample_mask = 0xffffffff;
		bool enable_point_size_builtin = true;
		bool enable_point_size_default = false;
		float default_point_size = 1.0f;
		bool enable_frag_depth_builtin = true;
		bool enable_frag_stencil_ref_builtin = true;
		bool disable_rasterization = false;
		bool capture_output_to_buffer = false;
		bool swizzle_texture_samples = false;
		bool tess_domain_origin_lower_left = false;
		bool multiview = false;
		bool multiview_layered_rendering = true;
		bool view_index_from_device_index = false;
		bool dispatch_base = false;
		bool texture_1D_as_2D = false;
		bool emulate_reversed_depth_viewport = false;

		// Enable use of Metal argument buffers.
		// MSL 2.0 must also be enabled.
		bool argument_buffers = false;

		// Defines Metal argument buffer tier levels.
		// Uses same values as Metal MTLArgumentBuffersTier enumeration.
		enum class ArgumentBuffersTier
		{
			Tier1 = 0,
			Tier2 = 1,
		};

		// When using Metal argument buffers, indicates the Metal argument buffer tier level supported by the Metal platform.
		// Ignored when Options::argument_buffers is disabled.
		// - Tier1 supports writable images on macOS, but not on iOS.
		// - Tier2 supports writable images on macOS and iOS, and higher resource count limits.
		// Tier capabilities based on recommendations from Apple engineering.
		ArgumentBuffersTier argument_buffers_tier = ArgumentBuffersTier::Tier1;

		// Enables specifick argument buffer format with extra information to track SSBO-length
		bool runtime_array_rich_descriptor = false;

		// Ensures vertex and instance indices start at zero. This reflects the behavior of HLSL with SV_VertexID and SV_InstanceID.
		bool enable_base_index_zero = false;

		// Fragment output in MSL must have at least as many components as the render pass.
		// Add support to explicit pad out components.
		bool pad_fragment_output_components = false;

		// Specifies whether the iOS target version supports the [[base_vertex]] and [[base_instance]] attributes.
		bool ios_support_base_vertex_instance = false;

		// Use Metal's native frame-buffer fetch API for subpass inputs.
		bool use_framebuffer_fetch_subpasses = false;

		// Enables use of "fma" intrinsic for invariant float math
		bool invariant_float_math = false;

		// Emulate texturecube_array with texture2d_array for iOS where this type is not available
		bool emulate_cube_array = false;

		// Allow user to enable decoration binding
		bool enable_decoration_binding = false;

		// Requires MSL 2.1, use the native support for texel buffers.
		bool texture_buffer_native = false;

		// Forces all resources which are part of an argument buffer to be considered active.
		// This ensures ABI compatibility between shaders where some resources might be unused,
		// and would otherwise declare a different IAB.
		bool force_active_argument_buffer_resources = false;

		// Metal has no transform-feedback (stream-out) stage. When set, outputs decorated with
		// XfbBuffer/XfbStride/Offset are ALSO written to bound device byte buffers, emulating
		// VK_EXT_transform_feedback. Requires capture_output_to_buffer
		// on a vertex shader: the capture record index (primitive-ordered, established by the
		// caller's dispatch) doubles as the transform-feedback vertex index. The runtime binds:
		//  - each *used* xfb buffer b (0..3) as a byte pointer at [[buffer(xfb_buffer_index_base + b)]]
		//  - a ulong[8] parameter array at [[buffer(xfb_params_buffer_index)]]:
		//    [0..3] = per-buffer capture start (bytes, from the Begin counter),
		//    [4..7] = per-buffer capacity: the TOTAL usable byte size of binding b measured from
		//    the same base as the start value and the spvXfb{b} pointer — NOT "bytes remaining
		//    after start". The emitted guard is start + (index+1)*stride <= capacity; writes that
		//    would exceed it are dropped whole-vertex per buffer (never-garbage overflow clamp).
		//    All runtime values (buffer base addresses, starts, capacities) must be 4-byte
		//    aligned — the stores are 32-bit typed.
		// Unsupported capture shapes (arrays, matrices, composites, non-32-bit scalars) throw a
		// structured error rather than silently dropping decorated outputs.
		bool capture_xfb_outputs = false;

		// Elements [cull_clip_saturate_first, cull_clip_saturate_end) of the
		// stage's ClipDistance output array are CULL-born (a cull->clip merge upstream).
		// At the very end of main — after the raw values were copied to the clip user
		// varyings, so fragment-side reads stay raw — each such element saturates to a
		// sign-preserving extreme (d < 0 ? -1e-18 : 1e18). Interpolation then keeps a
		// primitive with any non-negative vertex visible everywhere but a sub-pixel band
		// (true cull keeps it whole), while an all-negative primitive still clips out
		// entirely — Vulkan cull semantics at pixel granularity on Metal's clip-only HW.
		uint32_t cull_clip_saturate_first = 0xFFFFFFFFu;
		uint32_t cull_clip_saturate_end = 0;
		uint32_t xfb_buffer_index_base = 13; // buffers 13,14,15,16 by default; MoltenVK overrides
		uint32_t xfb_params_buffer_index = 17;

		// MeshEXT only: Metal drops a directly-dispatched mesh grid whose
		// total threadgroup count reaches maxTotalThreadgroupsPerMeshGrid (2^20 on Apple silicon;
		// the limit is EXCLUSIVE — exactly 2^20 already drops). The caller works around it by
		// routing oversized mesh-only dispatches through a companion object+mesh PSO whose object
		// stub slices the grid into <=(2^20 - 1)-threadgroup slabs and passes payload
		// {slabOrigin, fullGrid}. When set, the mesh entry point grows an OPTIONAL payload
		// argument gated on [[function_constant(65500)]]:
		//   const object_data spvMeshSlabArgs& spvMeshSlab [[payload, function_constant(spvMeshSlabOn)]]
		// plus entry fixups that remap gl_WorkGroupID/gl_GlobalInvocationID (+= slabOrigin) and
		// gl_NumWorkGroups (= fullGrid) under the same constant. One MSL source serves both PSOs:
		// the plain mesh-only PSO specializes with the constant unset/false (remap folds away —
		// the sub-cap fast path is unchanged), the companion with true. Throws if the module
		// declares SpecId 65500 (index collision) or a TaskPayloadWorkgroupEXT variable (the
		// [[payload]] slot is taken; such modules belong to task+mesh pipelines, which never
		// need the companion).
		bool mesh_slab_dispatch = false;

		// Aligns each resource in an argument buffer to its assigned index value, id(N),
		// by adding synthetic padding members in the argument buffer struct for any resources
		// in the argument buffer that are not defined and used by the shader. This allows
		// the shader to index into the correct argument in a descriptor set argument buffer
		// that is shared across shaders, where not all resources in the argument buffer are
		// defined in each shader. For this to work, an MSLResourceBinding must be provided for
		// all descriptors in any descriptor set held in an argument buffer in the shader, and
		// that MSLResourceBinding must have the basetype and count members populated correctly.
		// The implementation here assumes any inline blocks in the argument buffer is provided
		// in a Metal buffer, and doesn't take into consideration inline blocks that are
		// optionally embedded directly into the argument buffer via add_inline_uniform_block().
		bool pad_argument_buffer_resources = false;

		// Forces the use of plain arrays, which works around certain driver bugs on certain versions
		// of Intel Macbooks. See https://github.com/KhronosGroup/SPIRV-Cross/issues/1210.
		// May reduce performance in scenarios where arrays are copied around as value-types.
		bool force_native_arrays = false;

		// If a shader writes clip distance, also emit user varyings which
		// can be read in subsequent stages.
		bool enable_clip_distance_user_varying = true;

		// In a tessellation control shader, assume that more than one patch can be processed in a
		// single workgroup. This requires changes to the way the InvocationId and PrimitiveId
		// builtins are processed, but should result in more efficient usage of the GPU.
		bool multi_patch_workgroup = false;

		// Use storage buffers instead of vertex-style attributes for tessellation evaluation
		// input. This may require conversion of inputs in the generated post-tessellation
		// vertex shader, but allows the use of nested arrays.
		bool raw_buffer_tese_input = false;

		// If set, a vertex shader will be compiled as part of a tessellation pipeline.
		// It will be translated as a compute kernel, so it can use the global invocation ID
		// to index the output buffer.
		bool vertex_for_tessellation = false;

		// Assume that SubpassData images have multiple layers. Layered input attachments
		// are addressed relative to the Layer output from the vertex pipeline. This option
		// has no effect with multiview, since all input attachments are assumed to be layered
		// and will be addressed using the current ViewIndex.
		bool arrayed_subpass_input = false;

		// Whether to use SIMD-group or quadgroup functions to implement group non-uniform
		// operations. Some GPUs on iOS do not support the SIMD-group functions, only the
		// quadgroup functions.
		bool ios_use_simdgroup_functions = false;

		// If set, the subgroup size will be assumed to be one, and subgroup-related
		// builtins and operations will be emitted accordingly. This mode is intended to
		// be used by MoltenVK on hardware/software configurations which do not provide
		// sufficient support for subgroups.
		bool emulate_subgroups = false;

		// If nonzero, a fixed subgroup size to assume. Metal, similarly to VK_EXT_subgroup_size_control,
		// allows the SIMD-group size (aka thread execution width) to vary depending on
		// register usage and requirements. In certain circumstances--for example, a pipeline
		// in MoltenVK without VK_PIPELINE_SHADER_STAGE_CREATE_ALLOW_VARYING_SUBGROUP_SIZE_BIT_EXT--
		// this is undesirable. This fixes the value of the SubgroupSize builtin, instead of
		// mapping it to the Metal builtin [[thread_execution_width]]. If the thread
		// execution width is reduced, the extra invocations will appear to be inactive.
		// If zero, the SubgroupSize will be allowed to vary, and the builtin will be mapped
		// to the Metal [[thread_execution_width]] builtin.
		uint32_t fixed_subgroup_size = 0;

		enum class IndexType
		{
			None = 0,
			UInt16 = 1,
			UInt32 = 2
		};

		// The type of index in the index buffer, if present. For a compute shader, Metal
		// requires specifying the indexing at pipeline creation, rather than at draw time
		// as with graphics pipelines. This means we must create three different pipelines,
		// for no indexing, 16-bit indices, and 32-bit indices. Each requires different
		// handling for the gl_VertexIndex builtin. We may as well, then, create three
		// different shaders for these three scenarios.
		IndexType vertex_index_type = IndexType::None;

		// If set, a dummy [[sample_id]] input is added to a fragment shader if none is present.
		// This will force the shader to run at sample rate, assuming Metal does not optimize
		// the extra threads away.
		bool force_sample_rate_shading = false;

		// If set, gl_HelperInvocation will be set manually whenever a fragment is discarded.
		// Some Metal devices have a bug where simd_is_helper_thread() does not return true
		// after a fragment has been discarded. This is a workaround that is only expected to be needed
		// until the bug is fixed in Metal; it is provided as an option to allow disabling it when that occurs.
		bool manual_helper_invocation_updates = true;

		// If set, subgroup add-reductions and add-scans are lowered to an explicit fold over
		// the lanes simd_active_threads_mask() reports as active, instead of to simd_sum() /
		// simd_prefix_exclusive_sum(). SPIR-V defines OpGroupNonUniformIAdd over the ACTIVE
		// lanes only; the direct mapping inherits whatever the hardware does about inactive
		// ones. This lowering cannot observe an inactive lane's register residue by
		// construction, so A/B-ing it isolates that class of defect in a real workload.
		// It costs a 32-step fold per reduction — a diagnostic, not a shipping default.
		bool safe_subgroup_reduce = false;

		// If set, a scheduling separator is emitted after floating-point subgroup operations
		// vulnerable to Metal's active-lane-mask CSE fold (see subgroup_op_needs_barrier:
		// FP reductions, FP inclusive/exclusive scans, FP ClusteredReduce >= 4, and defensive
		// FP BroadcastFirst/AllEqual — NOT integer/bitwise ops, ballots, votes, elect,
		// bit extraction, find-LSB/MSB, bit-count, shuffles, ClusteredReduce < 4, or explicit
		// Broadcast), and each separated operation is forced to its own temporary.
		//
		// WHY: macOS 27's Metal compiler treats simd_* floating-point reductions as a pure
		// function of their value operand and CSEs identical calls across divergent active-lane
		// masks. Hardware tests on Apple Silicon confirmed float/half simd_max and float
		// simd_sum fold across divergent masks while integer simd_max and ballot do not;
		// other FP ops are kept fenced defensively.
		//
		// The barrier is semantically a no-op — it constrains the compiler, not the program — so
		// this is safe to leave on; it is an option because it costs a scheduling fence per
		// subgroup op and should be switchable off once the platform is fixed.
		//
		// On MSL 3.2+ the separator is atomic_thread_fence(mem_none, seq_cst, simdgroup scope)
		// rather than simdgroup_barrier: the separator can sit in divergent control flow, where
		// MSL forbids a SIMD-group barrier. On Apple9 and
		// Apple11, MTLCompilerService keys subgroup CSE on (intrinsic, operand_SSA_value), so
		// floating-point reductions/scans/ClusteredReduce>=4 also wrap value operands in
		// spvSgArg(T) ([[clang::optnone]]) so cached SSA values cannot be CSE'd across masks
		//The option keeps its name so conversion options and serialization do not move.
		bool subgroup_op_barrier = false;

		// If set, extra checks will be emitted in fragment shaders to prevent writes
		// from discarded fragments. Some Metal devices have a bug where writes to storage resources
		// from discarded fragment threads continue to occur, despite the fragment being
		// discarded. This is a workaround that is only expected to be needed until the
		// bug is fixed in Metal; it is provided as an option so it can be enabled
		// only when the bug is present.
		bool check_discarded_frag_stores = false;

		// If set, Lod operands to OpImageSample*DrefExplicitLod for 1D and 2D array images
		// will be implemented using a gradient instead of passing the level operand directly.
		// Some Metal devices have a bug where the level() argument to depth2d_array<T>::sample_compare()
		// in a fragment shader is biased by some unknown amount, possibly dependent on the
		// partial derivatives of the texture coordinates. This is a workaround that is only
		// expected to be needed until the bug is fixed in Metal; it is provided as an option
		// so it can be enabled only when the bug is present.
		bool sample_dref_lod_array_as_grad = false;

		// MSL doesn't guarantee coherence between writes and subsequent reads of read_write textures.
		// This inserts fences before each read of a read_write texture to ensure coherency.
		// If you're sure you never rely on this, you can set this to false for a possible performance improvement.
		// Note: Only Apple's GPU compiler takes advantage of the lack of coherency, so make sure to test on Apple GPUs if you disable this.
		bool readwrite_texture_fences = true;

		// Lower the ORDERING half of SPIR-V memory semantics that Metal's atomic
		// functions cannot express. Every MSL atomic function takes memory_order_relaxed only, so an
		// atomic whose semantics carry Release / Acquire / AcquireRelease / SequentiallyConsistent
		// (the Vulkan memory model's message-passing primitives) was emitted with NO ordering at all,
		// and image message passing raced inside one dispatch (e.g. Vulkan CTS
		// dEQP-VK.memory_model.write_after_read.* image message-passing tests).
		//
		// When set, and only on MSL 3.2+ (the first version with atomic_thread_fence taking an order
		// and a scope — the same line emit_barrier() draws), for an atomic with semantics S and
		// memory scope M:
		//   classes = S's storage-class bits: Uniform|CrossWorkgroup -> mem_device,
		//             Workgroup|Subgroup -> mem_threadgroup, Image -> mem_texture;
		//   Release | AcquireRelease | SequentiallyConsistent -> a fence BEFORE the atomic,
		//   Acquire | AcquireRelease | SequentiallyConsistent -> a fence AFTER it,
		//   each `atomic_thread_fence(<classes>, memory_order_seq_cst, <scope from M>)`, where
		//   Device / QueueFamily / CrossDevice -> thread_scope_device, Workgroup ->
		//   thread_scope_threadgroup, Subgroup -> thread_scope_simdgroup, and Invocation /
		//   ShaderCallKHR emit nothing (in this fork a shader call runs in the calling thread).
		//   OpAtomicCompareExchange uses the union of its Equal and Unequal semantics.
		// The texel availability / visibility operands get the same fence with mem_texture:
		// OpImageWrite ... MakeTexelAvailable -> AFTER the write; OpImageRead / OpImageFetch ...
		// MakeTexelVisible -> BEFORE the read.
		// Relaxed semantics, or semantics with no storage class Metal can fence, emit NOTHING new,
		// so the output is byte-identical to the unset option for them. Below MSL 3.2 nothing is
		// emitted either.
		// It also lets OpMemoryBarrier through in vertex, fragment and every other execution
		// model on MSL 3.2+ (emit_barrier used to drop it outside compute / task / mesh / tesc), with
		// the Workgroup / Subgroup classes ignored there and nothing emitted when no class is left.
		//
		// Default TRUE. Disabling reproduces legacy relaxed-only atomic emission; part of the shader-cache key.
		bool memory_model_fences = true;

		// Metal 3.1 introduced a Metal regression bug which causes infinite recursion during 
		// Metal's analysis of an entry point input structure that is itself recursive. Enabling
		// this option will replace the recursive input declaration with a alternate variable of
		// type void*, and then cast to the correct type at the top of the entry point function.
		// The bug has been reported to Apple, and will hopefully be fixed in future releases.
		bool replace_recursive_inputs = false;

		// If set, manual fixups of gradient vectors for cube texture lookups will be performed.
		// All released Apple Silicon GPUs to date behave incorrectly when sampling a cube texture
		// with explicit gradients. They will ignore one of the three partial derivatives based
		// on the selected major axis, and expect the remaining derivatives to be partially
		// transformed.
		bool agx_manual_cube_grad_fixup = false;

		// The target GPU supports Metal's 64-bit atomic surface — which is
		// ONLY void-returning unsigned min/max on device memory, relaxed order (MSL spec
		// 6.16.4.6, Table 6.28; Apple9/M3+; the Feature Set Tables' "full set of 64-bit
		// atomic operations" footnote refers to this min/max set being on all platforms,
		// NOT to the 32-bit op list — every other 64-bit atomic builtin
		// rejects ulong). Enables lowering 64-bit OpAtomicUMin/UMax with UNUSED results
		// to atomic_min/max_explicit; every other 64-bit atomic shape keeps its
		// structured reject.
		bool supports_device_atomic64_min_max = false;

		// Lower every 64-bit Storage/PhysicalStorageBuffer atomic through a
		// driver-owned 32-bit-CAS lock table with elected-lane SIMD serialization
		// (elected-lane SIMD-serialized lock-table protocol). Mutually exclusive with
		// supports_device_atomic64_min_max — the driver enables exactly one owner.
		// Non-RT stages receive the table's device address through the implicit
		// spvAtomic64LockTableAddr argument (needs_atomic64_lock_table()); RT stages read
		// it from their context/scheduler-params blocks.
		bool emulate_device_atomic64 = false;
		uint32_t atomic64_lock_table_buffer_index = 26;

		// Log2 of the lock table's cell count, i.e. the emitted hash keeps
		// this many top bits of the Fibonacci product. MUST equal the log2 of the cell
		// count the driver actually allocates (MVKDevice.mm, mvkAtomic64LockCellsLog2) —
		// a shader emitted for a larger table than exists indexes off the end of the
		// buffer and corrupts whatever follows it. The driver is the single source of
		// truth and passes this down; it is serialized into the pipeline-cache key so a
		// size change cannot rehydrate MSL built for the old size.
		// 12 = 4096 cells = the shipped default this option generalizes.
		uint32_t atomic64_lock_table_cells_log2 = 12;

		// MEASUREMENT MODE — emit the emulation with the lock and its two
		// device seq_cst fences REMOVED, keeping the elected-lane protocol, the ballots,
		// the broadcasts and the read-modify-write itself. RACY BY CONSTRUCTION: two
		// SIMD-groups touching one address concurrently can lose an update, so this is
		// NOT a correctness configuration and must never be a default. (Within a
		// SIMD-group the leader still serializes the group's lanes, so intra-group
		// same-address work stays exact; distinct addresses stay exact outright.)
		//
		// Diagnostic mode for isolating lock-contention cost from the elected-lane
		// protocol and ballot/broadcast overhead during profiling.
		//
		// Delivery proof, because "no effect" and "never delivered" look identical in a
		// result: the emitted MSL carries the SPV_A64_LOCK_FREE_UNSAFE banner and loses
		// spvA64Acquire entirely, so a shader dump settles which arm actually ran.
		// Serialized into the pipeline-cache key so a cache written in one arm cannot
		// rehydrate into the other.
		bool atomic64_lock_free_unsafe = false;

		// Demote every 64-bit float in the module to 32-bit before
		// emission. MSL has no double type at any language version on any Metal
		// device, and shaderFloat64 is never advertised — a module carrying
		// OpTypeFloat 64 can appear in modules generated for targets with scalar FP64
		// reduction accumulators; without this option compilation fails at the Metal
		// frontend. Only layout-free shapes are demoted: scalar doubles in
		// Function/Private storage and SSA temporaries, where precision is the
		// only observable difference. Anything layout-bearing or
		// bit-pattern-observable (double struct members / vectors / matrices /
		// arrays, doubles behind non-local pointers, OpBitcast of a double
		// value, Pack/UnpackDouble2x32, double specialization constants) is a
		// structured reject: those modules fail loudly today and must keep
		// failing loudly rather than silently corrupt layouts or bit patterns.
		bool demote_fp64_to_fp32 = false;

		// Metal will discard fragments with side effects under certain circumstances prematurely.
		// Example: CTS test dEQP-VK.fragment_operations.early_fragment.discard_no_early_fragment_tests_depth
		// Test will render a full screen quad with varying depth [0,1] for each fragment.
		// Each fragment will do an operation with side effects, modify the depth value and
		// discard the fragment. The test expects the fragment to be run due to:
		// https://registry.khronos.org/vulkan/specs/1.0-extensions/html/vkspec.html#fragops-shader-depthreplacement
		// which states that the fragment shader must be run due to replacing the depth in shader.
		// However, Metal may prematurely discards fragments without executing them
		// (I believe this to be due to a greedy optimization on their end) making the test fail.
		// This option enforces fragment execution for such cases where the fragment has operations
		// with side effects. Provided as an option hoping Metal will fix this issue in the future.
		bool force_fragment_with_side_effects_execution = false;

		// If set, adds a depth pass through statement to circumvent the following issue:
		// When the same depth/stencil is used as input and depth/stencil attachment, we need to
		// force Metal to perform the depth/stencil write after fragment execution. Otherwise,
		// Metal will write to the depth attachment before fragment execution. This happens
		// if the fragment does not modify the depth value.
		bool input_attachment_is_ds_attachment = false;

		// If BuiltInPosition is not written, automatically disable rasterization.
		// The result can be queried with get_is_rasterization_disabled.
		bool auto_disable_rasterization = false;

		// Use Fast Math pragmas in MSL code, based on SPIR-V float controls and FP ExecutionModes.
		// Requires MSL 3.2 or above, and has no effect with earlier MSL versions.
		bool use_fast_math_pragmas = false;

		// Lower OpTraceRayKHR through Metal intersection function
		// buffers (MSL 4.0) so any-hit/intersection stages can run during
		// traversal, selected by SBT-embedded function handles. Must be set
		// identically for every stage of a ray tracing pipeline: it changes the
		// spvTravPayload struct that travels through the intersector.
		bool rt_intersection_function_buffer = false;

		// Byte capacity reserved in the traversal payload for the
		// app's ray payload when rt_intersection_function_buffer is enabled.
		// Must match across all stages of a pipeline (frozen per-pipeline ABI).
		uint32_t rt_max_ray_payload_size = 64;

		// Constant-folded plain fast path. Non-zero enables it:
		// an OpTraceRayKHR whose ray-flags operand is a non-specialization
		// constant containing every bit of this mask provably never runs a
		// traversal-time function, so it is lowered with the plain intersector
		// and no ray_data traversal payload (a large AGX throughput win — the
		// payload combined with the closest-hit/miss table dispatch in one
		// function is the dominant ifb-path cost). The pipeline sets the mask
		// from its stage list: OpaqueKHR (0x1) if it has any-hit stages,
		// SkipAABBsKHR (0x200) if it has intersection stages. Must be set
		// identically for every stage of a pipeline.
		uint32_t rt_plain_trace_flags_mask = 0;

		// SPIR-V ray-flag bits applied to every OpTraceRayKHR's
		// TRAVERSAL configuration (SkipTrianglesKHR/SkipAABBsKHR from the
		// pipeline's VK_PIPELINE_CREATE_RAY_TRACING_SKIP_*_BIT_KHR create flags).
		// They steer the intersector and the plain-fold provability check only;
		// IncomingRayFlagsKHR reads back the plain trace operand WITHOUT these
		// bits (the operand is what the spec exposes). Must be set identically
		// for every stage of a pipeline.
		uint32_t rt_pipeline_trace_flags = 0;

		// The pipeline contains intersection stages. A hit group
		// with BOTH an any-hit and an intersection shader legally serves both
		// triangle geometry (any-hit runs) and AABB geometry (intersection
		// runs), but a Metal function-buffer entry holds ONE handle of ONE
		// kind, and a kind mismatch is undefined (observed: wrong results or a
		// GPU page fault). So when
		// set, hit records carry two handle banks (+16 bbox-kind, +24
		// triangle-kind) and OpTraceRayKHR lowers to a dual-pass traversal:
		// triangles first (bounding boxes culled, bank +24), then procedural
		// (triangles forced opaque + culled, bank +16, tmax clamped to the
		// triangle winner). Must be set identically for every stage.
		bool rt_procedural_hit_groups = false;

		// Guard every dispatch THROUGH AN SBT RECORD on the record being
		// non-null, i.e. emit spvRecLive() and AND it into each such call site.
		//
		// A shader-binding-table record of all zeroes is a NULL SHADER and nothing must
		// run for it. The registry makes that legal unless the pipeline opts out:
		// VUID-vkCmdTraceRaysKHR-flags-03511 .. -03514 require the accessed miss /
		// any-hit / closest-hit / intersection entry to be non-zero ONLY when the
		// pipeline carries the matching VK_PIPELINE_CREATE_RAY_TRACING_NO_NULL_*_
		// SHADERS_BIT_KHR. This fork's handle is {kind, fnIndex[3], pad[4]} with
		// 0xFFFFFFFF for "unused", so testing the sentinel ALONE reads a zeroed record
		// as "call visible function slot 0", which can dispatch an unintended shader
		// or cause infinite recursion.
		//
		// Diagnostic toggle: when false, spvRecLive() is emitted as `return true;`.
		// Must remain true in production and be set identically for every stage
		// of a pipeline, and it is part of the shader-cache key for that reason.
		bool rt_null_record_guard = true;

		// Whether the trace helper saves the
		// CALLER's current-ray block on entry and restores it before returning.
		//
		// spvTraceRay / spvTraceRayPlain open by copying the dispatch context's current-ray and
		// current-hit fields into locals, and put them back at every exit, so that a NESTED trace
		// issued from a closest-hit or miss stage is transparent to that stage's builtins. In a
		// RAY-GENERATION stage there is no caller ray state to protect: no raygen builtin reads
		// any saved field, the scheduler never initialises them, and every trace re-points
		// `ctx.payload` and `ctx.hitAttributes` before it dispatches anything. The block is
		// therefore dead weight in a raygen — and it is not free weight, because state kept live
		// across Metal's intersect() is what this design pays for.
		//
		// SkipRaygen (the default) emits caller-ray save/restore in every stage except ray
		// generation, avoiding unnecessary live register state across Metal's intersect().
		// Always emits save/restore in all stages; Never omits it in all stages (unsafe for
		// recursive traces; intended strictly for diagnostic comparison).
		//
		// Must be set identically for every stage of a pipeline, and it is part of the
		// shader-cache key for that reason.
		//
		// ⚠ THE UNDERLYING TYPE IS uint8_t ON PURPOSE, AND IT IS ABOUT PADDING, NOT SIZE. This
		// member sits among the trailing bools of a struct MoltenVK compares with memcmp over its
		// whole extent (mvk::SPIRVToMSLConversionOptions::matches(), SPIRVToMSLConverter.cpp:51)
		// to decide whether a cached conversion may be reused. A 4-byte-aligned member here forces
		// 3 bytes of padding in front of itself, and memcmp compares padding bytes like any other.
		// Those bytes are deterministic today only because the constructor memsets mslOptions to
		// zero before assigning a value-initialised temporary over it — one line, in one place,
		// keeping a memcmp honest. A byte-sized underlying type needs no padding and removes that
		// dependence; the three enumerators need one byte.
		//
		// MEASURED on this header, both halves separately (a sizeof probe, and a cereal probe
		// built the way mvkValidateCerealArchiveSize() is — mvk::countbuf + BinaryOutputArchive —
		// driving the driver's own serialize definitions):
		//
		//                                       uint32_t              uint8_t
		//   sizeof CompilerMSL::Options         224                   220
		//   archived bytes for this member        4                     1
		//   real padding of CompilerMSL::Options 13                    12
		//   ... of SPIRVToMSLConversionOptions   70                    73  (sizeof stays 344)
		//   ... of SPIRVToMSLConversionConfiguration 191               194  (sizeof stays 528)
		//
		// The two containers do NOT shrink — they are 8-aligned and absorb the 4 bytes — so their
		// padding constants go UP by 3 while the inner one goes DOWN by 1. Those three constants
		// live in MVKPipeline.mm's mvkValidateCerealArchiveSize() calls and the driver refuses
		// nothing if they are wrong, it prints [MVK-BUILD-ERROR] with the true numbers.
		enum class RTTraceCtxSave : uint8_t
		{
			SkipRaygen = 0,
			Always = 1,
			Never = 2,
		};
		RTTraceCtxSave rt_trace_ctx_save = RTTraceCtxSave::SkipRaygen;

		// Byte capacity reserved in the
		// traversal payload for the COMMITTED HIT ATTRIBUTES when
		// rt_intersection_function_buffer is enabled — the `uchar hitAttributes[M]` field of
		// `ray_data spvTravPayload`. The emitter clamps it to [8, 32] and rounds it up to a
		// multiple of 8, so this field's exact value never produces an illegal layout; 32 is
		// the advertised maxRayHitAttributeSize and the value to use when the size is unknown.
		//
		// Traversal payload size directly affects Apple Silicon ray-tracing throughput, so
		// callers should pass the smallest hit-attribute byte capacity required by the pipeline.
		//
		// A `uint8_t` because 32 fits in one and a wider type would drag alignment padding into
		// a struct MoltenVK compares with memcmp over its whole extent
		// (mvk::SPIRVToMSLConversionOptions::matches) — the same reason RTTraceCtxSave above is
		// byte-sized. Archived with the rest of these options, so a shader-cache entry made at
		// one capacity can never be served to a pipeline that asked for another. Must be set
		// identically for every stage of a pipeline (frozen per-pipeline ABI).
		uint8_t rt_max_hit_attribute_size = 32;

		// Bounds-check every uniform-buffer and storage-buffer load and
		// store against the BOUND RANGE of the descriptor it goes through, as
		// VK_KHR_robustness2's robustBufferAccess2 defines it: an access whose byte
		// range is not wholly inside the descriptor's range reads zero per component
		// and its stores are discarded. The bound arrives through the per-descriptor
		// metadata channel — the same `spvBufferSizeConstants` array OpArrayLength
		// already uses, whose element is the 8-byte record
		// `{ uint sizeBytes; uint texelOffsetAndFlags; }` (spelled `uint2` in MSL:
		// `.x` is the byte range, `.y` is reserved for the texel residual and the
		// null-descriptor bit). Setting this makes the compiler ask for that array
		// for EVERY buffer it can reach, not only for buffers that take OpArrayLength.
		//
		// The check is exact, so the implementation honours
		// robust{Storage,Uniform}BufferAccessSizeAlignment = 1: the compared range is
		// the accessed bytes against `sizeBytes`, with no rounding.
		//
		// An access this compiler cannot bound EXACTLY is a structured reject, never a
		// silently unchecked access — see robust_buffer_access_reject() for the list.
		// Shipping "robustness on the shapes we happened to handle" is the failure this
		// refusal exists to prevent.
		bool robust_buffer_access = false;



		// `robustBufferAccess2` for vertex input. Vulkan requires an attribute whose fetched
		// bytes are not entirely inside the bound vertex buffer's range to read zero; Metal
		// bounds-checks fixed-function vertex fetches against the bound MTLBuffer length instead,
		// which is weaker whenever the VkBuffer is a sub-range or carries an explicit `pSizes`.
		//
		// The same measurement says the fixed-function fetch is SAFE for any index — past the
		// MTLBuffer it reads zero, never a neighbouring allocation, and never faults — and that
		// its own out-of-bounds value is already the Vulkan one: the format-expanded zero,
		// `(0,0,0,1)` when the vertex format supplies fewer than four components (arm H).  So the
		// fetch and Metal's format conversion are KEPT, and with this option set the entry point
		// re-checks each `[[attribute(N)]]` member against the VULKAN bound and replaces it with
		// that same format-expanded zero when the bound rejects it.
		//
		// The bound arrives per attribute LOCATION in `vertex_bounds_buffer_index`'s table, one
		// `uint4` per location: `.x` the exclusive element bound, `.y` the divisor selector
		// (0 = per-vertex, 1..n = the instance divisor, 0xFFFFFFFF = a zero divisor), `.z` the
		// flags (bit 0: the OOB value's fourth component is one), `.w` reserved, written 0.
		//
		// A stage-in member this compiler cannot bound exactly is a structured reject, never a
		// silently unchecked attribute — see vertex_input_robustness_reject().
		bool vertex_input_robustness = false;

		// The Metal buffer index of the table above, and how many
		// locations it holds (the device's `maxVertexInputAttributes`).  Only read when
		// `vertex_input_robustness` is set and the entry point is a vertex shader.  An attribute
		// at a location the table does not cover is a structured reject, not an unchecked read
		// past the end of the driver's array.
		uint32_t vertex_bounds_buffer_index = 0;
		uint32_t vertex_bounds_count = 0;

		// Emulates sampler min/max reduction (VkSamplerReductionModeCreateInfo) where a device cannot apply it to a
		// sampler. Requires MSL 2.2 on macOS and MSL 2.3 on iOS. Each sampler binding's record source is declared with
		// add_dynamic_sampler_record() or add_constant_sampler_record(). Lowered: OpImageSample{Implicit,Explicit}Lod on
		// 2D, 2D array, 3D and cube images (except cube arrays with emulate_cube_array), and on 1D images with
		// texture_1D_as_2D; OpImageSampleProj{Implicit,Explicit}Lod on the non-cube forms. Never lowered: Dref, gather,
		// fetch, sparse and multisampled sites, constexpr samplers, and samplers reached through spvDynamicImageSampler.
		// Sites through a function's own sampler parameter are always lowered; callers pass a (0, 0) record for
		// undeclared and constexpr samplers.
		// A dynamic record's mode is tested at run time. Where a non-uniform sampler array index selects records with
		// and without a reduction mode within one derivative group, implicit-LOD sites through it are in non-uniform
		// control flow and their LOD is undefined there.
		bool emulate_sampler_reduction = false;

		// Buffer index of the per-stage sampler records array read by descriptor sets that do not use argument
		// buffers (or by all descriptor sets when sampler_records_per_stage_buffer is enabled). See
		// needs_sampler_records_buffer().
		uint32_t sampler_records_buffer_index = 16;

		// When set, descriptor sets that use argument buffers also read dynamic sampler records from the per-stage
		// sampler records buffer at sampler_records_buffer_index rather than from an argument buffer member at
		// kSamplerRecordsBufferBinding.
		bool sampler_records_per_stage_buffer = false;

		// Emulates VkSamplerCreateInfo::mipLodBias where native sampler LOD bias is unavailable or overridden.
		// Reads the bias field (bits 16-31 of word1, signed 8.8 fixed point) from the same sampler record table
		// and folds it into sample LOD, bias, gradient, fragment implicit sample, and OpImageQueryLod operands.
		bool emulate_sampler_lod_bias = false;

		// Enables fragment shader PerVertexKHR stage inputs lowered via Metal 4 vertex_value<T> (requires MSL 4.0+).
		bool enable_per_vertex_inputs = false;

		// Binds a device-resident 128B zero buffer for branchless device SSBO robustBufferAccess loads <= 128B.
		bool enable_device_robust_zero = false;
		uint32_t robust_zero_buffer_index = 15;

		// Narrows SubgroupBallot masks/locals to 32-bit uint when max subgroup width <= 32.
		bool subgroup_ballot_32bit = false;

		// When rt_intersection_function_buffer && rt_procedural_hit_groups is active on a
		// pipeline with intersection stages and no any-hit stage, Pass 1 traverses triangles via a plain hardware
		// intersector (plus opacity-cull intersection_query fallback) with zero IFB while Pass 2 traverses
		// procedural AABBs at the primary 64B-aligned hit-SBT base.
		bool rt_plain_triangle_pass = false;

		// Masks spvIfba.intersection_function_buffer base addresses with & ~63ul to exercise
		// 64-byte-aligned intersection-function-table address handling on Apple10+ GPUs.
		bool rt_test_apple10_ifb_mask64 = false;

		// Apple Silicon AGX fixed-function clipper fails to discard primitives whose clip-space
		// position carries w = ±inf (rasterizing exterior or center-directed rays instead of culling).
		// When enabled, vertex, tessellation evaluation, and mesh entry points sanitize
		// BuiltInPosition.w from ±inf to qNaN via an integer bitmask before clip-space / viewport fixups
		// so finite values, NaN, and w = 0.0 remain bit-exact while ±inf w discards cleanly.
		bool agx_sanitize_infinite_position_w = false;

		// Whole-pipeline closest-hit presence and world-space builtin reachability
		// allow pruning unused hardware intersector<> tags on non-IFB paths, while rt_monolithic_stage
		// omits shared headers/ABI structs and switches stage dispatches to ::spvDispatch{ClosestHit,Miss}.
		bool rt_has_closest_hit_stage = true;
		bool rt_needs_world_space_data = true;
		bool rt_monolithic_stage = false;

		// Forces [[position, invariant]] and invariant-store temporary materialization on rasterizing
		// Vertex, TessellationEvaluation, and MeshEXT shaders that explicitly output BuiltInPosition
		// (MSL >= 2.1, !capture_output_to_buffer). Defaults to false for upstream parity.
		bool force_position_invariant = false;

		// Minimum statically accessed scalar leaf bytes in a StorageClassUniform Block UBO before
		// demoting the largest qualifying UBO from `constant` to `const device` to relieve fixed-size
		// uniform register file saturation (0 disables demotion, preserving upstream output verbatim).
		uint32_t constant_buffer_device_demote_bytes = 0;

		// Optional secondary pressure floors gating constant_buffer_device_demote_bytes (0 = unconstrained).
		uint16_t constant_buffer_device_demote_min_descriptors = 0;
		uint16_t constant_buffer_device_demote_min_loads = 0;
		uint8_t constant_buffer_device_demote_min_ubos = 0;

		// Emit hybrid [[function_constant]] pairs (spvSmpRecX_k, spvSmpRecY_k)
		// guarded by is_function_constant_defined() for up to 8 scalar dynamic sampler-record bindings
		// per stage (excluding ray-tracing/intersection stages), enabling zero-overhead specialization
		// from one shared MTLLibrary while falling back cleanly to spvSamplerRecords[idx] when unset.
		bool sampler_record_function_constants = false;

		// Emit an FC-gated guarded mip-0 hardware gather() fast path
		// (spvSampleReduceCoreConst + typed spvSampleReduceGatherQuad overloads) for 2D/2D_array
		// float/half/depth sampler reductions when the sampler record is compile-time constant
		// (immutable sampler or specialized [[function_constant]] pair). Integer, 1D-as-2D, 3D,
		// Cube, RT, array, and helper-parameter sites unconditionally use spvSampleReduceCore.
		bool sampler_reduce_mip0_gather = false;

		bool is_ios() const
		{
			return platform == iOS;
		}

		bool is_macos() const
		{
			return platform == macOS;
		}

		bool use_quadgroup_operation() const
		{
			return is_ios() && !ios_use_simdgroup_functions;
		}

		void set_msl_version(uint32_t major, uint32_t minor = 0, uint32_t patch = 0)
		{
			msl_version = make_msl_version(major, minor, patch);
		}

		bool supports_msl_version(uint32_t major, uint32_t minor = 0, uint32_t patch = 0) const
		{
			return msl_version >= make_msl_version(major, minor, patch);
		}

		static uint32_t make_msl_version(uint32_t major, uint32_t minor = 0, uint32_t patch = 0)
		{
			return (major * 10000) + (minor * 100) + patch;
		}
	};

	const Options &get_msl_options() const
	{
		return msl_options;
	}

	void set_msl_options(const Options &opts)
	{
		msl_options = opts;
	}

	// Embedded any-hit for procedural hit groups.
	// Metal intersection functions cannot call traversal-time functions through tables,
	// so the pair is compiled separately and AIR-inlined via MTLLinkedFunctions
	// .privateFunctions. Non-empty on an AnyHitKHR module: emit a [[visible]] bool
	// function with the fixed embedded signature instead of an [[intersection(triangle…)]]
	// entry point (the function is named through the normal entry-point rename; this
	// name must match it). Non-empty on an IntersectionKHR module: declare the named
	// function extern and have spvReportIntersection call it before committing.
	// Not part of Options: a std::string member would break the byte-wise Options
	// comparison callers rely on.
	void set_rt_embedded_any_hit_name(std::string name)
	{
		rt_embedded_any_hit_name = std::move(name);
	}

	// SOFTWARE TRAVERSAL. Metal forbids every ray-traversal builtin
	// reached from an intersection function, call-graph-wide, so a pipeline whose any-hit
	// or intersection stage runs a ray query cannot use Metal intersection functions for
	// those stages at all. With
	// this set, the whole pipeline switches lowering: those stages become ordinary
	// [[visible]] spvDispatchContext functions like closest-hit and miss, and
	// OpTraceRayKHR walks an intersection_query loop that calls them per candidate rather
	// than handing Metal's traversal hardware an intersection-function buffer.
	//
	// ⚠ MUST BE IDENTICAL ACROSS EVERY STAGE CONVERSION OF ONE PIPELINE — it changes the
	// spvDispatchContext layout, the entry-point signature of two stage kinds and which
	// function table their handles index. MoltenVK carries it in
	// SPIRVToMSLConversionOptions so it participates in conversion-config matching and in
	// the pipeline-cache archive.
	//
	// ⚠ OFF BY DEFAULT AND SELECTED ONLY WHEN A RAY QUERY IS REACHABLE FROM ONE OF THOSE
	// STAGES, which is exactly the set of pipelines that cannot be created at all today.
	// A pipeline Metal can traverse in hardware must never take this path: the user
	// requirement is that pipelines Metal can traverse in hardware carry no regression.
	//
	// Not part of Options, for the same reason as the name above: Options is compared and
	// archived byte-wise by MoltenVK's cereal validator, and growing it breaks serialized
	// pipeline cache compatibility.
	void set_rt_software_traversal(bool enable)
	{
		rt_software_traversal = enable;
	}

	// Provide feedback to calling API to allow runtime to disable pipeline
	// rasterization if vertex shader requires rasterization to be disabled.
	bool get_is_rasterization_disabled() const
	{
		return is_rasterization_disabled && (get_entry_point().model == ExecutionModelVertex ||
		                                     get_entry_point().model == ExecutionModelTessellationControl ||
		                                     get_entry_point().model == ExecutionModelTessellationEvaluation ||
		                                     get_entry_point().model == ExecutionModelMeshEXT);
	}

	bool is_emitted_position_invariant() const
	{
		return position_invariant || forced_position_invariant;
	}

	// Provide feedback to calling API to allow it to pass an auxiliary
	// swizzle buffer if the shader needs it.
	bool needs_swizzle_buffer() const
	{
		return used_swizzle_buffer;
	}

	// Provide feedback to calling API to allow it to pass a buffer
	// containing STORAGE_BUFFER buffer sizes to support OpArrayLength.
	// The TOP-LEVEL implicit metadata buffer is needed only for a buffer whose
	// descriptor set is NOT an argument buffer; a buffer inside one reads its record through the
	// set's own `spvBufferSizeConstants` member instead, and the top-level argument it used to
	// force was declared, bound and never read.
	//
	// It is not cosmetic. Ray-tracing stages cannot take an implicit buffer at all (the driver
	// refuses the pipeline: "Stage N requires an implicit buffer-size buffer, which is not
	// supported in ray tracing stages"), so with the old predicate ANY buffer size in an RT stage
	// — every `robust_buffer_access` clamp included — failed pipeline creation even though the
	// argument buffer already carried the record. It also gives back one of Metal's 31 buffer
	// slots per stage, a ceiling this fork already has a title blocked by.
	bool needs_buffer_size_buffer() const
	{
		for (uint32_t var_id : buffers_requiring_array_length)
			if (!descriptor_set_is_argument_buffer(get_decoration(var_id, spv::DecorationDescriptorSet)))
				return true;
		return false;
	}

	// Provide feedback to the calling API that this vertex shader needs
	// the vertex-input bounds table bound at `vertex_bounds_buffer_index`.  True only when the
	// option is on, the entry point is a vertex shader, and the stage-in block actually carries
	// at least one `[[attribute]]` member — a vertex shader with no vertex input needs nothing.
	bool needs_vertex_bounds_buffer() const
	{
		return vertex_bounds_buffer_id != 0;
	}

	// Provide feedback to calling API to allow it to pass the device address
	// of the 64-bit-atomics lock table (emulate_device_atomic64; non-RT stages only — RT
	// stages receive the address through their context/scheduler-params blocks and alias
	// it in the stage prologue, so the internal variable exists there too but no API
	// argument must be bound).
	bool needs_atomic64_lock_table() const
	{
		return needs_atomic64_lock_table_addr && !is_ray_tracing_stage();
	}

	// True when at least one atomic actually lowered through the emulated
	// lock-table path (any stage). Lets the driver surface a cardinality-limited
	// perf warning — the emulated path is orders of magnitude slower than native
	// atomics under contention.
	bool uses_emulated_int64_atomics() const
	{
		return uses_emulated_atomic64;
	}

	// True when the emulated path fired AND every 64-bit atomic in the
	// module was the native-eligible shape (unused-result unsigned min/max on device
	// memory, the InterlockedMax-without-return idiom) — i.e. the module would have
	// been served entirely by supports_device_atomic64_min_max with emulation off.
	bool emulated_int64_atomics_min_max_only() const
	{
		return uses_emulated_atomic64 && !emulated_atomic64_beyond_min_max;
	}

	// Provide feedback to calling API to allow it to pass the per-stage sampler records
	// buffer.
	// Only meaningful after compile().
	bool needs_sampler_records_buffer() const
	{
		return sampler_records_buffer_id != 0;
	}

	// Provide feedback to calling API to allow it to bind the 128B device zero buffer
	// for branchless device SSBO robustBufferAccess loads (spvRobustZeroBuf).
	// Only meaningful after compile().
	bool needs_robust_zero_buffer() const
	{
		return used_robust_zero_buffer;
	}

	// Provide feedback to calling API to determine if the vertex shader writes
	// to PointSize. This allows the API to avoid declaring a point size output
	// when it is not needed.
	bool get_writes_to_point_size() const
	{
		return writes_to_point_size;
	}

	bool buffer_requires_array_length(VariableID id) const
	{
		return buffers_requiring_array_length.count(id) != 0;
	}


	// The id whose `spvDescMeta` record describes `img_id` — an
	// `OpSampledImage` result unwrapped to its IMAGE half, which is the descriptor the driver
	// writes a record for. Everything else is itself.
	uint32_t descriptor_meta_image_id(uint32_t img_id) const;

	// Provide feedback to calling API to allow it to pass a buffer
	// containing the view mask for the current multiview subpass.
	bool needs_view_mask_buffer() const
	{
		return msl_options.multiview && !msl_options.view_index_from_device_index;
	}

	// Provide feedback to calling API to allow it to pass a buffer
	// containing the dispatch base workgroup ID.
	bool needs_dispatch_base_buffer() const
	{
		return msl_options.dispatch_base && !msl_options.supports_msl_version(1, 2);
	}

	// Provide feedback to calling API to allow it to pass an output
	// buffer if the shader needs it.
	bool needs_output_buffer() const
	{
		return capture_output_to_buffer && stage_out_var_id != ID(0);
	}

	// Provide feedback to calling API to allow it to pass a patch output
	// buffer if the shader needs it.
	bool needs_patch_output_buffer() const
	{
		return capture_output_to_buffer && patch_stage_out_var_id != ID(0);
	}

	// Provide feedback to calling API to allow it to pass an input threadgroup
	// buffer if the shader needs it.
	bool needs_input_threadgroup_mem() const
	{
		return capture_output_to_buffer && stage_in_var_id != ID(0);
	}

	explicit CompilerMSL(std::vector<uint32_t> spirv);
	CompilerMSL(const uint32_t *ir, size_t word_count);
	explicit CompilerMSL(const ParsedIR &ir);
	explicit CompilerMSL(ParsedIR &&ir);

	// input is a shader interface variable description used to fix up shader input variables.
	// If shader inputs are provided, is_msl_shader_input_used() will return true after
	// calling ::compile() if the location were used by the MSL code.
	void add_msl_shader_input(const MSLShaderInterfaceVariable &input);

	// output is a shader interface variable description used to fix up shader output variables.
	// If shader outputs are provided, is_msl_shader_output_used() will return true after
	// calling ::compile() if the location were used by the MSL code.
	void add_msl_shader_output(const MSLShaderInterfaceVariable &output);

	// resource is a resource binding to indicate the MSL buffer,
	// texture or sampler index to use for a particular SPIR-V description set
	// and binding. If resource bindings are provided,
	// is_msl_resource_binding_used() will return true after calling ::compile() if
	// the set/binding combination was used by the MSL code.
	void add_msl_resource_binding(const MSLResourceBinding &resource);

	// Remap a SPIR-V subpass input (by DecorationInputAttachmentIndex) to a Metal
	// [[color(color_attachment_index)]] framebuffer-fetch slot when
	// use_framebuffer_fetch_subpasses is enabled.
	// When any subpass-input mapping is registered, ONLY subpass inputs whose
	// InputAttachmentIndex appears in this map use framebuffer fetch; unmapped
	// DimSubpassData inputs (e.g. depth/stencil attachments) remain on texture2d.
	void add_msl_subpass_input_color_attachment_mapping(uint32_t input_attachment_index,
	                                                    uint32_t color_attachment_index);

	// Remap a Vulkan fragment output Location to a Metal [[color(color_attachment_index)]]
	// slot. Pass k_unknown_location to suppress [[color(...)]] emission for an unused
	// attachment location while keeping enable_frag_output_mask,
	// pad_fragment_output_components, and DecorationComponent keyed on vulkan_location.
	void add_msl_fragment_output_color_attachment_mapping(uint32_t vulkan_location,
	                                                      uint32_t color_attachment_index);

	// Returns true after compile() if the given subpass-input variable ID was lowered
	// to Metal framebuffer fetch ([[color(N)]]) rather than texture2d.
	bool is_msl_subpass_input_framebuffer_fetched(uint32_t var_id) const;

	// Returns true after compile() if any active subpass-input variable explicitly mapped
	// via add_msl_subpass_input_color_attachment_mapping() was demoted back to texture2d
	// (e.g. MSAA, arrayed subpass input, OpImageQuerySamples, or mixed FB-fetch/texture helper).
	bool has_demoted_msl_framebuffer_fetch_subpass_input() const;

	// desc_set and binding are the SPIR-V descriptor set and binding of a buffer resource
	// in this shader. index is the index within the dynamic offset buffer to use. This
	// function marks that resource as using a dynamic offset (VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC
	// or VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC). This function only has any effect if argument buffers
	// are enabled. If so, the buffer will have its address adjusted at the beginning of the shader with
	// an offset taken from the dynamic offset buffer.
	void add_dynamic_buffer(uint32_t desc_set, uint32_t binding, uint32_t index);

	// Returns true after compile() iff any added dynamic-offset buffer binding
	// corresponds to an active, non-hidden resource variable in this entry point.
	bool has_active_dynamic_buffer() const;

	// desc_set and binding are the SPIR-V descriptor set and binding of a sampler or combined image sampler.
	// With emulate_sampler_reduction, sites through it read their record (a uint2) at element index + array
	// element of spvSamplerRecords: in the argument buffer of desc_set, at the id of the MSLResourceBinding whose
	// binding is kSamplerRecordsBufferBinding, or, for a discrete set (or when sampler_records_per_stage_buffer is
	// enabled), in the buffer at sampler_records_buffer_index.
	// A record is two words:
	// - word0 bits 0-15 and 16-31: minLod and maxLod, each unsigned 8.8 fixed point and required to be a multiple
	//   of 1/64. A maxLod below minLod reads as minLod.
	// - word1 bits 0-1: the mode, as VkSamplerReductionMode: 0 for the original sample (weighted
	//   average), 1 for MIN and 2 for MAX; 3 is reserved.
	// - word1 bits 2, 3 and 4: set for a LINEAR mag, min and mip filter.
	// - word1 bit 5: set for unnormalized coordinates.
	// - word1 bits 6-8, 9-11 and 12-14: the U, V and W address modes, as VkSamplerAddressMode.
	// - word1 bit 15: reserved, zero.
	// - word1 bits 16-31: mipLodBias as signed 8.8 fixed point, rounded up.
	// The record's bias plus a shader bias is clamped to [-15.999, 15.999].
	void add_dynamic_sampler_record(uint32_t desc_set, uint32_t binding, uint32_t index);

	// As add_dynamic_sampler_record(), but the record is the literal (word0, word1); for a single sampler only.
	// A record whose mode field (word1 bits 0-1) is zero leaves sites unchanged.
	void add_constant_sampler_record(uint32_t desc_set, uint32_t binding, uint32_t word0, uint32_t word1);

	// desc_set and binding are the SPIR-V descriptor set and binding of a buffer resource
	// in this shader. This function marks that resource as an inline uniform block
	// (VK_DESCRIPTOR_TYPE_INLINE_UNIFORM_BLOCK_EXT). This function only has any effect if argument buffers
	// are enabled. If so, the buffer block will be directly embedded into the argument
	// buffer, instead of being referenced indirectly via pointer.
	void add_inline_uniform_block(uint32_t desc_set, uint32_t binding);

	// Byte-extent inline-uniform-block overload: registers an inline uniform block with its exact
	// Vulkan descriptor byte extent (> 0; throws CompilerError on 0). Emits a 16-byte-aligned
	// opaque wrapper `struct alignas(16) spvIUB_<id> { ulong data[2 * N16]; };` inside the
	// argument buffer, enforces odd-slot leading alignment padding, and uses byte_extent for
	// robustBufferAccess clamping.
	void add_inline_uniform_block(uint32_t desc_set, uint32_t binding, uint32_t byte_extent);

	// When using MSL argument buffers, we can force "classic" MSL 1.0 binding schemes for certain descriptor sets.
	// This corresponds to VK_KHR_push_descriptor in Vulkan.
	void add_discrete_descriptor_set(uint32_t desc_set);

	// Mark a descriptor set as DRIVER-SYNTHESIZED rather than Vulkan.
	//
	// `robust_buffer_access_applies` already exempts the compiler's own implicit buffers on the
	// grounds that only a real Vulkan descriptor carries a metadata record — but it recognises them
	// by the ABSENCE of DescriptorSet/Binding decorations, and a caller that synthesizes buffers
	// into the module (MoltenVK's GS->MeshEXT lowering does: an input SSBO, a primitive-count UBO
	// and the transform-feedback capture interface, all at a synthetic set above the user sets)
	// must decorate them so add_msl_resource_binding can remap them onto reserved Metal indices.
	// Those buffers are bound directly by the driver, never through a descriptor, so nothing ever
	// writes their entry in the buffer-size buffer: clamping against it reads ZERO and discards
	// every access. MEASURED before this call existed — on a robustBufferAccess2 device every
	// emulated geometry shader emitted nothing, because the mesh body's primitive count clamped to
	// 0 and each invocation early-returned (dEQP-VK.geometry.basic.* 11 passing -> 2).
	void add_robust_buffer_access_exempt_descriptor_set(uint32_t desc_set);

	// If an argument buffer is large enough, it may need to be in the device storage space rather than
	// constant. Opt-in to this behavior here on a per set basis.
	void set_argument_buffer_device_address_space(uint32_t desc_set, bool device_storage);

	// Opt-in on a per descriptor-set basis to represent uniform/storage buffer descriptors inside the
	// argument buffer struct as 16-byte `spvBufferDescriptor<AS T*>` ({ AS T* value; uint length; })
	// entries carrying their byte length inline, leaving other sets in
	// mixed pipelines on classic 8-byte pointer + spvBufferSizeConstants layout.
	void set_argument_buffer_sized_buffer_descriptors(uint32_t desc_set, bool enable);

	// Opt-in on a per descriptor-set basis to pack multi-planar YCbCr combined image-sampler bindings
	// inside the argument buffer struct in element-major `[N * P]` layout (plane p of element i at
	// index `i * P + p`), omitting separate `_plane1`/`_plane2` members.
	void set_argument_buffer_planes_element_major(uint32_t desc_set, bool enable);

	// Query after compilation is done. This allows you to check if an input location was used by the shader.
	bool is_msl_shader_input_used(uint32_t location);

	// Query after compilation is done. This allows you to check if an output location were used by the shader.
	bool is_msl_shader_output_used(uint32_t location);

	// If not using add_msl_shader_input, it's possible
	// that certain builtin attributes need to be automatically assigned locations.
	// This is typical for tessellation builtin inputs such as tess levels, gl_Position, etc.
	// This returns k_unknown_location if the location was explicitly assigned with
	// add_msl_shader_input or the builtin is not used, otherwise returns N in [[attribute(N)]].
	uint32_t get_automatic_builtin_input_location(BuiltIn builtin) const;

	// If not using add_msl_shader_output, it's possible
	// that certain builtin attributes need to be automatically assigned locations.
	// This is typical for tessellation builtin outputs such as tess levels, gl_Position, etc.
	// This returns k_unknown_location if the location were explicitly assigned with
	// add_msl_shader_output or the builtin were not used, otherwise returns N in [[attribute(N)]].
	uint32_t get_automatic_builtin_output_location(BuiltIn builtin) const;

	// NOTE: Only resources which are remapped using add_msl_resource_binding will be reported here.
	// Constexpr samplers are always assumed to be emitted.
	// No specific MSLResourceBinding remapping is required for constexpr samplers as long as they are remapped
	// by remap_constexpr_sampler(_by_binding).
	bool is_msl_resource_binding_used(ExecutionModel model, uint32_t set, uint32_t binding) const;

	// This must only be called after a successful call to CompilerMSL::compile().
	// For a variable resource ID obtained through reflection API, report the automatically assigned resource index.
	// If the descriptor set was part of an argument buffer, report the [[id(N)]],
	// or [[buffer/texture/sampler]] binding for other resources.
	// If the resource was a combined image sampler, report the image binding here,
	// use the _secondary version of this call to query the sampler half of the resource.
	// If no binding exists, uint32_t(-1) is returned.
	uint32_t get_automatic_msl_resource_binding(uint32_t id) const;

	// Same as get_automatic_msl_resource_binding, but should only be used for combined image samplers, in which case the
	// sampler's binding is returned instead. For any other resource type, -1 is returned.
	// Secondary bindings are also used for the auxillary image atomic buffer.
	uint32_t get_automatic_msl_resource_binding_secondary(uint32_t id) const;

	// Same as get_automatic_msl_resource_binding, but should only be used for combined image samplers for multiplanar images,
	// in which case the second plane's binding is returned instead. For any other resource type, -1 is returned.
	uint32_t get_automatic_msl_resource_binding_tertiary(uint32_t id) const;

	// Same as get_automatic_msl_resource_binding, but should only be used for combined image samplers for triplanar images,
	// in which case the third plane's binding is returned instead. For any other resource type, -1 is returned.
	uint32_t get_automatic_msl_resource_binding_quaternary(uint32_t id) const;

	// Compiles the SPIR-V code into Metal Shading Language.
	std::string compile() override;

	// Remap a sampler with ID to a constexpr sampler.
	// Older iOS targets must use constexpr samplers in certain cases (PCF),
	// so a static sampler must be used.
	// The sampler will not consume a binding, but be declared in the entry point as a constexpr sampler.
	// This can be used on both combined image/samplers (sampler2D) or standalone samplers.
	// The remapped sampler must not be an array of samplers.
	// Prefer remap_constexpr_sampler_by_binding unless you're also doing reflection anyways.
	void remap_constexpr_sampler(VariableID id, const MSLConstexprSampler &sampler);

	// Same as remap_constexpr_sampler, except you provide set/binding, rather than variable ID.
	// Remaps based on ID take priority over set/binding remaps.
	void remap_constexpr_sampler_by_binding(uint32_t desc_set, uint32_t binding, const MSLConstexprSampler &sampler);

	// If using CompilerMSL::Options::pad_fragment_output_components, override the number of components we expect
	// to use for a particular location. The default is 4 if number of components is not overridden.
	void set_fragment_output_components(uint32_t location, uint32_t components);

	void set_combined_sampler_suffix(const char *suffix);
	const char *get_combined_sampler_suffix() const;

	// Information about specialization constants that are translated into MSL macros
	// instead of using function constant
	// These must only be called after a successful call to CompilerMSL::compile().
	bool specialization_constant_is_macro(uint32_t constant_id) const;

	// Query after compilation is done.
	bool emits_mesh_slab_dispatch() const { return uses_mesh_slab_dispatch(); }
	bool needs_mesh_slab_spec_constant() const;
	uint32_t get_mesh_slab_spec_constant_id() const { return mesh_slab_spec_id; }

	// Reflection for hybrid [[function_constant]] sampler-record specialization.
	struct MSLSamplerRecordFunctionConstant
	{
		uint32_t desc_set = 0;
		uint32_t binding = 0;
		uint32_t constant_id_x = 0;
		uint32_t constant_id_y = 0;
		bool used_for_reduction = false;
		bool used_for_lod_bias = false;
		bool used_for_query_lod = false;
	};
	const std::vector<MSLSamplerRecordFunctionConstant> &get_sampler_record_function_constants() const
	{
		return sampler_record_function_constants;
	}

	// Returns a mask of SPIR-V FP Fast Math Mode flags, that represents the set of flags that can be applied
	// across all floating-point types. Each FPFastMathDefault execution mode operation identifies the flags
	// for one floating-point type, and the value returned here is a bitwise-AND combination across all types.
	// If incl_ops is enabled, the FPFastMathMode of any SPIR-V operations are also included in the bitwise-AND
	// to determine the minimal fast-math that applies to all default execution modes and all operations.
	// The returned value is also affected by execution modes SignedZeroInfNanPreserve and ContractionOff.
	uint32_t get_fp_fast_math_flags(bool incl_ops) const;

protected:
	// An enum of SPIR-V functions that are implemented in additional
	// source code that is added to the shader if necessary.
	enum SPVFuncImpl : uint8_t
	{
		SPVFuncImplNone,
		SPVFuncImplMod,
		SPVFuncImplSMod,
		SPVFuncImplRadians,
		SPVFuncImplDegrees,
		SPVFuncImplFindILsb,
		SPVFuncImplFindSMsb,
		SPVFuncImplFindUMsb,
		SPVFuncImplSSign,
		SPVFuncImplArrayCopy,
		SPVFuncImplArrayCopyMultidim,
		SPVFuncImplArrayCopyExtendedSrc,
		SPVFuncImplArrayCopyExtendedDst,
		SPVFuncImplTexelBufferCoords,
		SPVFuncImplImage2DAtomicCoords, // Emulate texture2D atomic operations
		SPVFuncImplGradientCube,
		SPVFuncImplFMul,
		SPVFuncImplFAdd,
		SPVFuncImplFSub,
		SPVFuncImplQuantizeToF16,
		SPVFuncImplCubemapTo2DArrayFace,
		SPVFuncImplUnsafeArray, // Allow Metal to use the array<T> template to make arrays a value type
		SPVFuncImplUnsafeArrayPtr, // Convert array-of-T* decay pointer (&arr) to spvUnsafeArray<T, N>* without losing pointee extent
		SPVFuncImplUnsafeArrayGet, // Branchless value-select read helper for small Function spvUnsafeArray<T, N>
		SPVFuncImplUnsafeArraySet, // Branchless value-select write helper for small Function spvUnsafeArray<T, N>
		SPVFuncImplUnsafeArraySetComp, // Branchless value-select vector-component write helper for small Function spvUnsafeArray<vec<T, M>, N>
		SPVFuncImplRobustZero, // Constant-space zero fallback and byte-offset helpers for branchless UBO robustBufferAccess loads
		SPVFuncImplRobustZeroDev, // Device-space zero fallback and byte-offset helpers for branchless SSBO robustBufferAccess loads <= 128B
		SPVFuncImplStorageMatrix, // Allow threadgroup construction of matrices
		SPVFuncImplInverse4x4,
		SPVFuncImplInverse3x3,
		SPVFuncImplInverse2x2,
		// It is very important that this come before *Swizzle, to ensure it's emitted before them.
		SPVFuncImplGetSwizzle,
		SPVFuncImplTextureSwizzle,
		SPVFuncImplSampleReduceCore,
		SPVFuncImplSampleReduceCube,
		SPVFuncImplSampleReduceGather,
		SPVFuncImplSampleReduceLevel,
		SPVFuncImplSampleReduceImplicit,
		SPVFuncImplSampleReduceBias,
		SPVFuncImplSampleReduceGrad,
		SPVFuncImplSampleReduceRecMinLod,
		SPVFuncImplQueryLodBias,
		SPVFuncImplGatherReturn,
		SPVFuncImplGatherCompareReturn,
		SPVFuncImplGatherSwizzle,
		SPVFuncImplGatherCompareSwizzle,
		SPVFuncImplGatherConstOffsets,
		SPVFuncImplGatherCompareConstOffsets,
		SPVFuncImplSubgroupBroadcast,
		SPVFuncImplSubgroupBroadcastFirst,
		SPVFuncImplSubgroupBallot,
		SPVFuncImplSubgroupBallotBitExtract,
		SPVFuncImplSubgroupBallotFindLSB,
		SPVFuncImplSubgroupBallotFindMSB,
		SPVFuncImplSubgroupBallotBitCount,
		SPVFuncImplSubgroupAllEqual,
		SPVFuncImplSubgroupActiveMask,
		SPVFuncImplSubgroupPhysLane,
		SPVFuncImplSubgroupShuffle,
		SPVFuncImplSubgroupSafeAddReduce,
		SPVFuncImplSubgroupSafeAddExclusiveScan,
		SPVFuncImplSubgroupShuffleXor,
		SPVFuncImplSubgroupShuffleXorDyn,
		SPVFuncImplSubgroupShuffleUp,
		SPVFuncImplSubgroupShuffleUpDyn,
		SPVFuncImplSubgroupShuffleDown,
		SPVFuncImplSubgroupShuffleDownDyn,
		SPVFuncImplSubgroupRotate,
		SPVFuncImplSubgroupIAdd64,
		SPVFuncImplSubgroupBitwiseReduce64,
		SPVFuncImplSubgroupLogicalScanBool,
		SPVFuncImplSubgroupWyllieMin,
		SPVFuncImplSubgroupWyllieMax,
		SPVFuncImplSubgroupWyllieMul,
		SPVFuncImplSubgroupWyllieAnd,
		SPVFuncImplSubgroupWyllieOr,
		SPVFuncImplSubgroupWyllieXor,
		SPVFuncImplSubgroupIs64Bit,
		SPVFuncImplSubgroupClusteredAdd,
		SPVFuncImplSubgroupClusteredFAdd = SPVFuncImplSubgroupClusteredAdd,
		SPVFuncImplSubgroupClusteredIAdd = SPVFuncImplSubgroupClusteredAdd,
		SPVFuncImplSubgroupClusteredMul,
		SPVFuncImplSubgroupClusteredFMul = SPVFuncImplSubgroupClusteredMul,
		SPVFuncImplSubgroupClusteredIMul = SPVFuncImplSubgroupClusteredMul,
		SPVFuncImplSubgroupClusteredMin,
		SPVFuncImplSubgroupClusteredFMin = SPVFuncImplSubgroupClusteredMin,
		SPVFuncImplSubgroupClusteredSMin = SPVFuncImplSubgroupClusteredMin,
		SPVFuncImplSubgroupClusteredUMin = SPVFuncImplSubgroupClusteredMin,
		SPVFuncImplSubgroupClusteredMax,
		SPVFuncImplSubgroupClusteredFMax = SPVFuncImplSubgroupClusteredMax,
		SPVFuncImplSubgroupClusteredSMax = SPVFuncImplSubgroupClusteredMax,
		SPVFuncImplSubgroupClusteredUMax = SPVFuncImplSubgroupClusteredMax,
		SPVFuncImplSubgroupClusteredAnd,
		SPVFuncImplSubgroupClusteredBitwiseAnd = SPVFuncImplSubgroupClusteredAnd,
		SPVFuncImplSubgroupClusteredLogicalAnd = SPVFuncImplSubgroupClusteredAnd,
		SPVFuncImplSubgroupClusteredOr,
		SPVFuncImplSubgroupClusteredBitwiseOr = SPVFuncImplSubgroupClusteredOr,
		SPVFuncImplSubgroupClusteredLogicalOr = SPVFuncImplSubgroupClusteredOr,
		SPVFuncImplSubgroupClusteredXor,
		SPVFuncImplSubgroupClusteredBitwiseXor = SPVFuncImplSubgroupClusteredXor,
		SPVFuncImplSubgroupClusteredLogicalXor = SPVFuncImplSubgroupClusteredXor,
		SPVFuncImplQuadBroadcast,
		SPVFuncImplQuadSwap,
		SPVFuncImplReflectScalar,
		SPVFuncImplRefractScalar,
		SPVFuncImplFaceForwardScalar,
		SPVFuncImplChromaReconstructNearest2Plane,
		SPVFuncImplChromaReconstructNearest3Plane,
		SPVFuncImplChromaReconstructLinear422CositedEven2Plane,
		SPVFuncImplChromaReconstructLinear422CositedEven3Plane,
		SPVFuncImplChromaReconstructLinear422Midpoint2Plane,
		SPVFuncImplChromaReconstructLinear422Midpoint3Plane,
		SPVFuncImplChromaReconstructLinear420XCositedEvenYCositedEven2Plane,
		SPVFuncImplChromaReconstructLinear420XCositedEvenYCositedEven3Plane,
		SPVFuncImplChromaReconstructLinear420XMidpointYCositedEven2Plane,
		SPVFuncImplChromaReconstructLinear420XMidpointYCositedEven3Plane,
		SPVFuncImplChromaReconstructLinear420XCositedEvenYMidpoint2Plane,
		SPVFuncImplChromaReconstructLinear420XCositedEvenYMidpoint3Plane,
		SPVFuncImplChromaReconstructLinear420XMidpointYMidpoint2Plane,
		SPVFuncImplChromaReconstructLinear420XMidpointYMidpoint3Plane,
		SPVFuncImplExpandITUFullRange,
		SPVFuncImplExpandITUNarrowRange,
		SPVFuncImplConvertYCbCrBT709,
		SPVFuncImplConvertYCbCrBT601,
		SPVFuncImplConvertYCbCrBT2020,
		SPVFuncImplDynamicImageSampler,
		SPVFuncImplRayQueryIntersectionParams,
		SPVFuncImplRayQueryAdjustTMax,
		SPVFuncImplAtomic64Emu,
		SPVFuncImplVariableDescriptor,
		SPVFuncImplVariableSizedDescriptor,
		SPVFuncImplVariableDescriptorArray,
		SPVFuncImplVariableSizedDescriptorArray,
		SPVFuncImplArrayLength,
		SPVFuncImplPaddedStd140,
		SPVFuncImplPaddedArrayElement,
		SPVFuncImplTailTrimmedArray,
		SPVFuncImplReduceAdd,
		SPVFuncImplImageFence,
		SPVFuncImplDemoteCorrelatedBranch,
		SPVFuncImplTextureCast,
		SPVFuncImplMulExtended,
		SPVFuncImplSetMeshOutputsEXT,
		SPVFuncImplAssume,
		SPVFuncImplSubgroupArgBarrier,
		SPVFuncImplLaunderPtr,
		// Emitted BEFORE the RT helpers below (std::set order is enum order) —
		// spvTraceRay derives its Metal structure from the Vulkan AS address through it.
		SPVFuncImplAccelerationStructureFromAddress,
		SPVFuncImplRaySchedulerParams,
		SPVFuncImplRayTravPayload,
		SPVFuncImplRayDispatchContext,
		SPVFuncImplRayTraceRayPlainFold,
		SPVFuncImplRayTraceRaySkipChit,
		SPVFuncImplRayTraceRayIFBSkipChit,
		SPVFuncImplRayExecuteCallable,
		SPVFuncImplGetVertexValue,
		SPVFuncImplSanitizeInfPositionW,
	};

	// If the underlying resource has been used for comparison then duplicate loads of that resource must be too
	// Use Metal's native frame-buffer fetch API for subpass inputs.
	void emit_texture_op(const Instruction &i, bool sparse) override;
	void emit_binary_ptr_op(uint32_t result_type, uint32_t result_id, uint32_t op0, uint32_t op1, const char *op);
	std::string to_ptr_expression(uint32_t id, bool register_expression_read = true);
	void emit_binary_unord_op(uint32_t result_type, uint32_t result_id, uint32_t op0, uint32_t op1, const char *op);
	void emit_binary_ord_op(uint32_t result_type, uint32_t result_id, uint32_t op0, uint32_t op1, const char *op);
	void emit_instruction(const Instruction &instr) override;
	void emit_glsl_op(uint32_t result_type, uint32_t result_id, uint32_t op, const uint32_t *args,
	                  uint32_t count) override;
	void emit_spv_amd_shader_trinary_minmax_op(uint32_t result_type, uint32_t result_id, uint32_t op,
	                                           const uint32_t *args, uint32_t count) override;
	void reset(uint32_t iteration_count) override;
	void on_memory_barrier_flush() override;
	void emit_block_instructions(SPIRBlock &block) override;
	void emit_header() override;
	void emit_function_prototype(SPIRFunction &func, const Bitset &return_flags) override;
	void emit_sampled_image_op(uint32_t result_type, uint32_t result_id, uint32_t image_id, uint32_t samp_id) override;
	struct SubgroupBuiltinDeps
	{
		bool needs_invocation_id = false;
		bool needs_subgroup_size = false;
		bool needs_local_invocation_index = false;
	};
	bool stage_supports_subgroup_lane_builtin() const;
	bool use_32bit_subgroup_active_mask() const;
	bool use_uniform_shuffle_fast_path(uint32_t mask_or_delta_id) const;
	SubgroupBuiltinDeps subgroup_op_builtin_deps(spv::Op opcode, const uint32_t *args, uint32_t length) const;
	void require_subgroup_func(SPVFuncImpl fn, bool allow_recompile = true);
	std::string subgroup_lane_uint_expr();
	std::string subgroup_size_uint_expr(bool prefer_static_size = false);
	std::string subgroup_unsigned_delta_uint_expr(uint32_t id);
	void emit_subgroup_op(const Instruction &i) override;
	std::string to_subgroup_arg_expression(uint32_t op0, bool wrap_arg);
	void emit_subgroup_unary_op(uint32_t result_type, uint32_t result_id, uint32_t op0, const char *op,
	                            bool wrap_arg);
	void emit_subgroup_binary_op_cast(uint32_t result_type, uint32_t result_id, uint32_t op0,
	                                  const std::string &arg1_expr, const char *op, SPIRType::BaseType input_type,
	                                  SPIRType::BaseType expected_result_type);
	void emit_subgroup_cluster_op(uint32_t result_type, uint32_t result_id, uint32_t cluster_size, uint32_t op0,
	                              const char *op, bool wrap_arg = false);
	void emit_subgroup_cluster_op_cast(uint32_t result_type, uint32_t result_id, uint32_t cluster_size, uint32_t op0,
	                                   const char *op, SPIRType::BaseType input_type,
	                                   SPIRType::BaseType expected_result_type);
	void emit_subgroup_64bit_unary_overloads(const char *func_name);
	void emit_subgroup_64bit_binary_overloads(const char *func_name, const char *arg1_type, const char *arg1_name);
	void emit_subgroup_wyllie_helpers(const char *tag, const char *combine_op, const char *ident_expr,
	                                  bool is_func_combine, bool emit_reduce64, bool emit_scans);
	void emit_subgroup_op_barrier(uint32_t id);
	bool subgroup_op_needs_barrier(const Instruction &i) const;
	static bool subgroup_op_is_lane_local_pure(spv::Op op);
	std::string to_texture_op(const Instruction &i, bool sparse, bool *forward,
	                          SmallVector<uint32_t> &inherited_expressions) override;
	void emit_fixup() override;
	void emit_position_transform_statements(const std::string &pos_expr, const std::string &viewport_idx_expr = "");
	std::string allocate_synthesized_struct_member_name(uint32_t struct_type_id, uint32_t mbr_idx,
	                                                    const std::string &raw_candidate, bool is_builtin = false,
	                                                    bool is_interface_struct = false);
	void emit_ignore_intersection() override;
	void emit_terminate_ray() override;
	bool emit_entry_point_return() override;
	void emit_prologue_pointer_ref(const std::string &addr_space, const SPIRType &type, uint32_t var_id,
	                               const std::string &ptr_expr);
	std::string to_struct_member(const SPIRType &type, uint32_t member_type_id, uint32_t index,
	                             const std::string &qualifier = "");
	void emit_struct_member(const SPIRType &type, uint32_t member_type_id, uint32_t index,
	                        const std::string &qualifier = "", uint32_t base_offset = 0) override;
	std::string type_to_glsl(const SPIRType &type, uint32_t id, bool member, bool allow_restrict = true);
	std::string type_to_glsl(const SPIRType &type, uint32_t id = 0) override;
	std::string struct_decl_attribute(const SPIRType &type) override;
	void emit_block_hints(const SPIRBlock &block) override;
	void emit_mesh_entry_point();
	void emit_mesh_outputs();
	void emit_mesh_tasks(SPIRBlock &block) override;
	void emit_workgroup_initialization(const SPIRVariable &var) override;

	struct StageIOLeafStep
	{
		enum Kind : uint8_t
		{
			Member = 0,
			ArrayElem = 1,
			MatrixCol = 2,
			Split64Half = 3
		};
		Kind kind = Member;
		uint32_t index = 0;
		uint32_t type_id = 0;
		StageIOLeafStep() = default;
		StageIOLeafStep(Kind k, uint32_t idx, uint32_t tid) : kind(k), index(idx), type_id(tid) {}
	};

	struct MeshOutputDirectSlot
	{
		uint32_t var_id = 0;
		SmallVector<uint32_t> member_path;
		uint32_t ib_member_index = UINT32_MAX;
		uint32_t i64_hi_ib_member_index = UINT32_MAX;
		uint32_t i64_orig_type_id = 0;
		uint32_t location = UINT32_MAX;
		uint32_t component = 0;
		int32_t clip_hw_elem = -1;
		BuiltIn builtin = BuiltInMax;
	};

	struct MeshOutputDirectStoreAction
	{
		enum DiamondRole : uint8_t
		{
			DiamondNone = 0,
			DiamondPreStore = 1,
			DiamondBranchStore = 2,
			DiamondMergeStore = 3
		};
		uint32_t packet_id = 0;
		uint32_t slot_index = 0;
		SmallVector<uint32_t> composite_slot_indices;
		uint32_t composite_prefix_depth = 0;
		uint32_t composite_type_id = 0;
		uint32_t elem_idx_id = 0;
		int8_t vector_comp_index = -1;
		bool is_first_in_packet = false;
		bool is_last_in_packet = false;
		bool packet_has_partial_position = false;
		DiamondRole diamond_role = DiamondNone;
		uint32_t diamond_id = 0;
		uint32_t diamond_temp_index = 0;
		bool diamond_capture_idx = false;
	};

	struct MeshDirectDiamondPlan
	{
		struct SlotTemp
		{
			uint32_t slot_index = 0;
			uint32_t spirv_type_id = 0;
			SlotTemp() = default;
			SlotTemp(uint32_t sl, uint32_t tid) : slot_index(sl), spirv_type_id(tid) {}
		};
		uint32_t diamond_id = 0;
		bool per_primitive = false;
		uint32_t header_block_id = 0;
		uint32_t merge_block_id = 0;
		uint32_t packet_id = 0;
		bool has_merge_stores = false;
		bool idx_captured_in_header = false;
		SmallVector<SlotTemp> pre_temps;
		SmallVector<SlotTemp> diam_temps;
	};

	struct MeshOutputDirectChainStep
	{
		uint32_t base_id = 0;
		uint32_t elem_idx_id = 0;
		bool is_root_step = false;
		bool emit_index_expr = false;
	};

	struct MeshOutputDirectPlan
	{
		bool direct_indices = false;
		bool direct_vertices = false;
		bool direct_primitives = false;
		bool direct_sizes = false;
		bool direct_sizes_conditional = false;
		bool emit_default_prim_epilogue = false;
		bool tg_indices_packed_u16 = false;
		bool set_mesh_outputs_unconditional = false;
		bool has_any_set_mesh_outputs = false;

		std::unordered_set<uint32_t> vertex_vars;
		std::unordered_set<uint32_t> primitive_vars;
		std::vector<MeshOutputDirectSlot> vertex_slots;
		std::vector<MeshOutputDirectSlot> primitive_slots;
		std::string vertex_default_point_size_member;
		std::string vertex_clip_hw_member;
		bool has_synthetic_default_prim_builtin = false;

		std::unordered_map<uint32_t, MeshOutputDirectStoreAction> vertex_store_actions;
		std::unordered_map<uint32_t, MeshOutputDirectStoreAction> primitive_store_actions;
		std::unordered_set<uint32_t> index_store_offsets;
		std::unordered_map<uint32_t, MeshOutputDirectChainStep> chain_steps;
		std::unordered_map<uint32_t, uint32_t> direct_copy_obj_sources;
		std::unordered_map<uint32_t, SmallVector<uint32_t>> pure_expr_operands;
		std::unordered_map<uint32_t, MeshDirectDiamondPlan> diamonds;
		std::unordered_map<uint32_t, SmallVector<uint32_t>> diamond_headers;
		std::unordered_map<uint32_t, SmallVector<uint32_t>> diamond_merges;

		void clear()
		{
			direct_indices = false;
			direct_vertices = false;
			direct_primitives = false;
			direct_sizes = false;
			direct_sizes_conditional = false;
			emit_default_prim_epilogue = false;
			tg_indices_packed_u16 = false;
			set_mesh_outputs_unconditional = false;
			has_any_set_mesh_outputs = false;
			vertex_vars.clear();
			primitive_vars.clear();
			vertex_slots.clear();
			primitive_slots.clear();
			vertex_default_point_size_member.clear();
			vertex_clip_hw_member.clear();
			has_synthetic_default_prim_builtin = false;
			vertex_store_actions.clear();
			primitive_store_actions.clear();
			index_store_offsets.clear();
			chain_steps.clear();
			direct_copy_obj_sources.clear();
			pure_expr_operands.clear();
			diamonds.clear();
			diamond_headers.clear();
			diamond_merges.clear();
		}

		bool any_direct() const
		{
			return direct_indices || direct_vertices || direct_primitives || direct_sizes || emit_default_prim_epilogue;
		}

		bool is_direct_output_var(uint32_t var_id, uint32_t prim_indices_id) const
		{
			if (var_id == 0)
				return false;
			if (direct_indices && var_id == prim_indices_id)
				return true;
			if (direct_vertices && vertex_vars.count(var_id) != 0)
				return true;
			if (direct_primitives && primitive_vars.count(var_id) != 0)
				return true;
			return false;
		}

		bool is_direct_store_offset(uint32_t offset) const
		{
			if (direct_indices && index_store_offsets.count(offset) != 0)
				return true;
			if (direct_vertices && vertex_store_actions.count(offset) != 0)
				return true;
			if (direct_primitives && primitive_store_actions.count(offset) != 0)
				return true;
			return false;
		}
	};

	struct DirectChainIndex
	{
		std::string expr;
		bool is_local_tmp = false;
	};

	struct ActiveDirectPacketEmit
	{
		std::string var_name;
		std::string index_expr;
	};

	struct ActiveDirectDiamondEmit
	{
		std::string idx_var;
		std::vector<std::string> pre_vars;
		std::vector<std::string> diam_vars;
	};

	void analyze_mesh_output_direct_emission();
	bool build_mesh_direct_slots(bool per_primitive, uint32_t block_type_id,
	                             std::vector<MeshOutputDirectSlot> &out_slots,
	                             std::unordered_set<uint32_t> &out_vars,
	                             std::string &out_default_point_size_member,
	                             std::string &out_clip_hw_member,
	                             bool *out_has_synthetic_prim_builtin = nullptr);
	void require_non_simple_continue_block();
	void consume_direct_mesh_unused_index_expr(uint32_t id, std::unordered_set<uint32_t> &visited);
	bool try_emit_direct_mesh_access_chain(const Instruction &instr);
	bool try_emit_direct_mesh_copy_object(const Instruction &instr);
	bool try_emit_direct_mesh_store(const Instruction &instr);
	void emit_direct_mesh_diamond_header_hoists(uint32_t blk_id);
	void emit_direct_mesh_diamond_merge_entries(uint32_t blk_id);
	const char *tg_packed_u16_elem_type_name() const;
	void emit_direct_mesh_packet_slot(const MeshOutputDirectSlot &slot, uint32_t block_type_id,
	                                  const std::string &pkt_var, const std::string &rhs_expr,
	                                  bool per_primitive, int8_t comp_index = -1,
	                                  bool suppress_pos_transform = false);
	void clear_direct_mesh_emit_state();

	// Allow Metal to use the array<T> template to make arrays a value type
	std::string type_to_array_glsl(const SPIRType &type, uint32_t variable_id) override;
	std::string to_pointer_expression(uint32_t id, bool register_expression_read = true) override;
	std::string to_enclosed_pointer_expression(uint32_t id, bool register_expression_read = true) override;
	std::string to_pointer_expression_impl(uint32_t id, bool enclosed, bool register_expression_read);
	bool access_chain_base_requires_volatile_device(uint32_t id) const;
	bool access_chain_base_requires_coherent_device(uint32_t id) const;
	bool access_chain_base_has_psb_qualifier(uint32_t id, bool check_vol, bool check_coh) const;
	bool access_chain_psb_member_has_qualifiers(const Instruction &inst, const SPIRType *base_ptr_type,
	                                            bool check_vol, bool check_coh) const;
	std::string format_psb_address_space(uint32_t id, bool force_const, bool force_vol, bool force_coh = false) const;
	bool can_reinterpret_psb_lvalue_to_canonical_pointer(uint32_t id, const SPIRType &ptr_type) const;
	std::string format_canonical_psb_pointer_type(uint32_t id, const SPIRType &ptr_type);
	std::string format_psb_native_c_array_ptr_type(uint32_t id, const SPIRType &ptr_type, bool force_const = false,
	                                               bool packed_elem = false);
	std::string ptr_chain_stride_cast_expression(uint32_t base, const SPIRType &ptr_type,
	                                             const SPIRType &pointee_type, const std::string &intptr_expr,
	                                             bool cast_to_packed_vec, bool &is_packed) override;
	void dereference_access_chain_base(uint32_t base, const SPIRType &pointee_type, std::string &expr,
	                                   bool &is_packed) override;
	uint32_t get_unpadded_psb_array_stride_msl(uint32_t arr_tid, bool is_packed, bool row_major) const;
	bool is_packed_vec3_psb_array_type(uint32_t arr_tid) const;
	bool is_psb_array_element_chain(uint32_t cid) const;
	bool is_bare_psb_pointer_chain(uint32_t cid, bool exclude_direct_canonical_root = false,
	                               uint32_t nat_align = 0) const;
	bool rewrite_psb_unsafe_array_lvalue_to_native_c_array(uint32_t chain_or_base_id, std::string &lval,
	                                                       bool force_const = false);
	void emit_psb_unaligned_byte_load(const std::string &dst_lval, const std::string &byte_ptr_expr,
	                                  uint32_t byte_off, const SPIRType &t, uint32_t tid,
	                                  const SPIRType *phys_t, bool m_packed, bool m_tr, bool is_vol,
	                                  const char *src_aq, uint32_t matrix_stride, uint32_t align_bytes,
	                                  bool dst_native_arr, bool in_struct, uint32_t depth = 0);
	void emit_psb_unaligned_byte_store(const std::string &byte_ptr_expr, uint32_t byte_off,
	                                   const std::string &src_rval, const SPIRType &t, uint32_t tid,
	                                   const SPIRType *phys_t, bool m_packed, bool m_tr, bool is_vol,
	                                   const char *dst_aq, uint32_t matrix_stride, uint32_t align_bytes,
	                                   bool src_native_arr, bool in_struct, uint32_t depth = 0);
	std::string constant_op_expression(const SPIRConstantOp &cop, bool inside_block_like_struct_scope = false,
	                                 bool inside_struct_scope = false) override;

	bool variable_decl_is_remapped_storage(const SPIRVariable &variable, StorageClass storage) const override;

	// GCC workaround of lambdas calling protected functions (for older GCC versions)
	std::string variable_decl(const SPIRType &type, const std::string &name, uint32_t id = 0) override;
	std::string variable_decl(const SPIRVariable &variable) override;

	// Metal's intersection_query neither stores the ray flags it was reset
	// with nor tolerates being wrapped (opaque type: no inheritance, no struct fields), so
	// OpRayQueryGetRayFlagsKHR — whose value the CTS supplies at RUNTIME through a UBO —
	// is lowered through a parallel `uint <name>_spv_flags` shadow variable co-declared
	// with each plain ray-query variable and written at OpRayQueryInitializeKHR. Gated on
	// the module actually containing the getter (uses_ray_query_get_flags, set during
	// preprocessing) so every other ray-query module emits exactly as before. Shapes the
	// shadow cannot follow (queries in arrays, reached through function parameters, or
	// used outside the entry function) throw structured errors, never emit garbage.
	bool uses_ray_query_get_flags = false;
	std::unordered_set<uint32_t> declared_ray_query_shadows;

	// The per-query TLAS ADDRESS shadow.
	// OpRayQueryGetIntersectionInstanceShaderBindingTableRecordOffsetKHR reads the
	// per-instance SBT-offset table at +16 inside the range of the TLAS the QUERY was
	// initialized with — the one value a query has, in every execution model alike — so
	// OpRayQueryInitializeKHR stores that address in a `ulong <name>_spv_tlas` shadow
	// co-declared with the query (the `_spv_flags` precedent above), and the getter
	// derefs the shadow. Gated on the module containing the getter
	// (uses_ray_query_record_offset, set during preprocessing) so every other ray-query
	// module emits exactly as before. Unlike the flags shadow, this one FOLLOWS the
	// query: a query held in a one-dimensional array gets a `ulong <name>_spv_tlas[N]`
	// shadow indexed by the same subscript, and a query passed to a helper function gets
	// a paired `thread ulong&` (or array reference) parameter appended right after it,
	// supplied at every call site (emit_function_prototype / to_func_call_arg) — the
	// shapes today's lowering accepts through the implicit-argument route keep converting
	//The only shapes refused are multi-dimensional query arrays and
	// a query reached through an access chain this compiler cannot rewrite; both throw a
	// structured error naming the shape, never emit a table read of the wrong TLAS.
	bool uses_ray_query_record_offset = false;

	// Set during preprocessing when an OpRayQueryInitializeKHR is
	// REACHABLE FROM THE ENTRY POINT. It only matters for the two stages that become
	// Metal intersection functions (any-hit, intersection), where Metal forbids every
	// traversal builtin -- both intersection_query and intersector<>, through the whole
	// static call graph, for any tag set, after DCE. Reachability is the faithful predicate
	// because the prohibition is per-call-graph and not per-module.
	bool uses_ray_query_init = false;
	std::unordered_set<uint32_t> declared_ray_query_tlas_shadows;
	std::string ray_query_tlas_shadow(uint32_t query_ptr_id, const char *op);
	bool ray_query_param_needs_shadow(const SPIRFunction::Parameter &arg) const;
	std::string ray_query_flags_shadow(uint32_t query_ptr_id, const char *op);
	bool ray_query_param_needs_flags_shadow(const SPIRFunction::Parameter &arg) const;
	// 64-bit-atomics emulation lock table (emulate_device_atomic64); set
	// during preprocessing for non-RT stages containing a device-family 64-bit atomic.
	bool needs_atomic64_lock_table_addr = false;
	uint32_t atomic64_lock_table_addr_id = 0;
	bool atomic64_uses_simd_lane_builtin() const;
	// Emission-time usage classification for the driver's cardinality-limited warnings
	// (uses_emulated_int64_atomics / emulated_int64_atomics_min_max_only above).
	bool uses_emulated_atomic64 = false;
	bool emulated_atomic64_beyond_min_max = false;


	// Result ids of 64-bit OpAtomicUMin/UMax instructions whose result no
	// other instruction consumes (populated during preprocessing). Metal's whole 64-bit
	// atomic surface is void-returning unsigned min/max on device memory (MSL spec
	// 6.16.4.6, Table 6.28 — Apple9), so exactly this shape can be lowered; a used
	// result would need the old value, which Metal cannot return.
	std::unordered_set<uint32_t> atomic64_result_unused;

	std::string image_type_glsl(const SPIRType &type, uint32_t id, bool member) override;
	std::string sampler_type(const SPIRType &type, uint32_t id, bool member);
	std::string builtin_to_glsl(BuiltIn builtin, StorageClass storage) override;
	std::string to_func_call_arg(const SPIRFunction::Parameter &arg, uint32_t id) override;
	std::string to_name(uint32_t id, bool allow_alias = true) const override;
	std::string to_function_name(const TextureFunctionNameArguments &args) override;
	std::string to_function_args(const TextureFunctionArguments &args, bool *p_forward) override;
	std::string to_initializer_expression(const SPIRVariable &var) override;
	std::string to_zero_initialized_expression(uint32_t type_id) override;
	std::string variable_zero_initializer_expression(const SPIRVariable &var) override;
	bool type_can_zero_initialize(const SPIRType &type) const override;
	bool variable_can_zero_initialize(const SPIRVariable &var) const override;
	bool temporary_can_zero_initialize(uint32_t id, const SPIRType &type) const override;
	const char *temporary_declaration_prefix(uint32_t result_id) const override;
	std::unordered_set<uint32_t> dead_maybe_unused_tmp_ids;
	// Sound Def-Before-Use analysis for StorageClassFunction array OpVariables.
	std::unordered_set<uint32_t> def_before_use_initialized_vars;
	void analyze_def_before_use();
	// Tight C++ scope placement for non-escaping RayQuery variables so Metal
	// emits air.deallocate_intersection_query immediately after the last RayQuery use.
	std::unordered_set<uint32_t> ray_query_analyzed_private_vars;
	std::unordered_map<uint32_t, std::pair<BlockID, BlockID>> ray_query_scoped_ranges;
	// Wave M (Rank #2): stateless raytracing::intersector promotion for non-escaping plain
	// RayQuery variables whose traversal requires no candidate interaction.
	struct StatelessRayQueryInfo
	{
		bool needs_world_space_data = false;
		bool needs_tmin = false;
		bool needs_wro = false;
		bool needs_wrd = false;
		bool needs_t_committed = false;
	};
	std::unordered_map<uint32_t, StatelessRayQueryInfo> stateless_ray_query_vars;
	void analyze_ray_query_scoping();
	bool variable_has_analyzed_private_scope(const SPIRVariable &var) const override;
	BlockID get_scoped_variable_close_block(uint32_t var_id, BlockID open_block_id) const override;
	std::unordered_set<uint32_t> collect_reachable_functions() const;

	std::string unpack_expression_type(std::string expr_str, const SPIRType &type, uint32_t physical_type_id,
	                                   bool is_packed, bool row_major) override;

	// Returns true for BuiltInSampleMask because gl_SampleMask[] is an array in SPIR-V, but [[sample_mask]] is a scalar in Metal.
	bool builtin_translates_to_nonarray(BuiltIn builtin) const override;

	std::string bitcast_glsl_op(const SPIRType &result_type, const SPIRType &argument_type) override;
	bool emit_complex_bitcast(uint32_t result_id, uint32_t id, uint32_t op0) override;
	bool skip_argument(uint32_t id) const override;
	std::string to_member_reference(uint32_t base, const SPIRType &type, uint32_t index, bool ptr_chain_is_resolved) override;
	std::string to_qualifiers_glsl(uint32_t id) override;
	void replace_illegal_names() override;
	void declare_constant_arrays();

	void replace_illegal_entry_point_names();
	void sync_entry_point_aliases_and_names();

	static const std::unordered_set<std::string> &get_reserved_keyword_set();
	static const std::unordered_set<std::string> &get_illegal_func_names();

	// Constant arrays containing matrices won't link properly into Metal libraries.
	// Matrix-free struct arrays can safely stay in file-scope `constant` address space.
	void declare_complex_constant_arrays();
	bool type_contains_matrix(const SPIRType &type, uint32_t depth = 0) const;
	bool can_emit_file_scope_constant_array(const SPIRType &type, bool fully_inlined) const;
	std::unordered_set<uint32_t> collect_directly_referenced_constant_arrays(
	    const std::unordered_set<uint32_t> &reachable_funcs) const;

	bool is_patch_block(const SPIRType &type);
	bool is_non_native_row_major_matrix(uint32_t id) override;
	bool member_is_non_native_row_major_matrix(const SPIRType &type, uint32_t index) override;
	std::string convert_row_major_matrix(std::string exp_str, const SPIRType &exp_type, uint32_t physical_type_id,
	                                     bool is_packed, bool relaxed) override;

	bool is_tesc_shader() const;
	bool is_tese_shader() const;
	bool is_mesh_shader() const;
	// True when this MeshEXT compile emits the slab payload machinery
	// (Options::mesh_slab_dispatch).
	bool uses_mesh_slab_dispatch() const;
	std::unordered_set<uint32_t> collect_occupied_function_constant_ids(
	    const std::unordered_map<uint32_t, ConstantID> *emitted_spec_ids = nullptr,
	    bool reserve_mesh_slab_default = true) const;
	uint32_t choose_mesh_slab_function_constant_id(const std::unordered_map<uint32_t, ConstantID> &emitted_spec_ids) const;
	void detect_task_payload_and_mesh_slab_usage();
	void isolate_task_payload_shared_structs();
	bool struct_has_explicit_layout_decorations(uint32_t type_id, const SPIRType &type, uint32_t depth = 0) const;
	bool type_contains_array_with_min_elems(const SPIRType &type, uint32_t min_elems, uint32_t depth = 0) const;
	bool is_demoted_mesh_slab_payload_var(uint32_t id) const;
	bool is_task_payload_shadow_var(uint32_t id) const;
	bool is_wrapped_task_payload_var(uint32_t id) const;
	void emit_task_payload_shadow_copy(uint32_t type_id, const SPIRType &type, const std::string &dst_expr,
	                                   const std::string &src_expr, uint32_t depth, bool parallel_outer);

	// fp64->fp32 demotion (Options::demote_fp64_to_fp32). Audits that every
	// Double in the module is a layout-free local scalar (structured reject otherwise),
	// then rewrites the IR in place: double constants become float constants and Double
	// types become Float, so downstream emission never sees a 64-bit float.
	void demote_fp64_to_fp32_pass();

	void preprocess_op_codes();
	void localize_global_variables();
	void extract_global_variables_from_functions();
	void mark_packable_structs();
	void mark_as_packable(SPIRType &type);
	void mark_as_workgroup_struct(SPIRType &type);

	std::unordered_map<uint32_t, std::set<uint32_t>> function_global_vars;
	void extract_global_variables_from_function(uint32_t func_id, std::set<uint32_t> &added_arg_ids,
	                                            std::unordered_set<uint32_t> &global_var_ids,
	                                            std::unordered_set<uint32_t> &processed_func_ids);
	uint32_t add_interface_block(StorageClass storage, bool patch = false);
	uint32_t add_interface_block_pointer(uint32_t ib_var_id, StorageClass storage);
	uint32_t add_meshlet_block(bool per_primitive);

	struct InterfaceBlockMeta
	{
		struct LocationMeta
		{
			uint32_t base_type_id = 0;
			uint32_t num_components = 0;
			bool flat = false;
			bool noperspective = false;
			bool centroid = false;
			bool sample = false;
		};
		std::unordered_map<uint32_t, LocationMeta> location_meta;
		bool strip_array = false;
		bool allow_local_declaration = false;
	};

	std::string to_tesc_invocation_id();
	void emit_local_masked_variable(const SPIRVariable &masked_var, bool strip_array);
	void add_variable_to_interface_block(StorageClass storage, const std::string &ib_var_ref, SPIRType &ib_type,
	                                     SPIRVariable &var, InterfaceBlockMeta &meta);
	void add_composite_variable_to_interface_block(StorageClass storage, const std::string &ib_var_ref,
	                                               SPIRType &ib_type, SPIRVariable &var, InterfaceBlockMeta &meta);
	void add_plain_variable_to_interface_block(StorageClass storage, const std::string &ib_var_ref,
	                                           SPIRType &ib_type, SPIRVariable &var, InterfaceBlockMeta &meta);
	bool add_component_variable_to_interface_block(StorageClass storage, const std::string &ib_var_ref,
	                                               SPIRVariable &var, const SPIRType &type,
	                                               InterfaceBlockMeta &meta);
	void add_plain_member_variable_to_interface_block(StorageClass storage,
	                                                  const std::string &ib_var_ref, SPIRType &ib_type,
	                                                  SPIRVariable &var, SPIRType &var_type,
	                                                  uint32_t mbr_idx, InterfaceBlockMeta &meta,
	                                                  const std::string &mbr_name_qual,
	                                                  const std::string &var_chain_qual,
	                                                  uint32_t &location, uint32_t &var_mbr_idx);
	void add_composite_member_variable_to_interface_block(StorageClass storage,
	                                                      const std::string &ib_var_ref, SPIRType &ib_type,
	                                                      SPIRVariable &var, SPIRType &var_type,
	                                                      uint32_t mbr_idx, InterfaceBlockMeta &meta,
	                                                      const std::string &mbr_name_qual,
	                                                      const std::string &var_chain_qual,
	                                                      uint32_t &location, uint32_t &var_mbr_idx,
	                                                      const Bitset &interpolation_qual);
	void add_tess_level_input_to_interface_block(const std::string &ib_var_ref, SPIRType &ib_type, SPIRVariable &var);
	void add_tess_level_input(const std::string &base_ref, const std::string &mbr_name, SPIRVariable &var);

	void ensure_struct_members_valid_vecsizes(SPIRType &struct_type, uint32_t &location);
	void fix_up_interface_member_indices(StorageClass storage, uint32_t ib_type_id);

	void mark_location_as_used_by_shader(uint32_t location, const SPIRType &type,
	                                     StorageClass storage, bool fallback = false);
	uint32_t ensure_correct_builtin_type(uint32_t type_id, BuiltIn builtin);
	uint32_t ensure_correct_input_type(uint32_t type_id, uint32_t location, uint32_t component,
	                                   uint32_t num_components, bool strip_array);

	void emit_custom_templates();
	void emit_custom_functions();
	void emit_rt_trace_ray_func(bool use_ifb, const char *fn_name, bool software = false,
	                            bool force_tier1_skip_chit = false);
	void emit_rt_execute_callable_func(bool monolithic_stage);
	const char *rt_preamble_inline_attr(bool mark_unused) const;
	bool rt_trace_ray_is_plain_folded(const uint32_t *ops) const;
	void analyze_rt_trace_slots(const SPIRFunction &func, bool &needs_trav_payload, bool &needs_local_hit_attrs) const;
	bool rt_entry_point_invokes_trace() const;
	const char *rt_sampler_records_base_expr(bool preload_leaf) const;
	// THE ONE PREDICATE behind the trace helper's caller-ray-state save and
	// every one of its restores, so the hardware and software flavours cannot drift apart. A
	// field saved under one answer and restored under another is a recursion bug no gate sees.
	bool rt_trace_saves_caller_ray_state() const;
	// The two VARIABLE-LENGTH ray_data fields of spvTravPayload,
	// each read from one place so the struct definition, every copy bound and every emitted
	// comment cannot drift apart. Both round and clamp, so no option value can produce an
	// illegal layout.
	uint32_t rt_trav_payload_bytes() const;
	uint32_t rt_trav_hit_attribute_bytes() const;
	void emit_resources();
	void emit_specialization_constants_and_structs();
	void emit_interface_block(uint32_t ib_var_id);
	bool maybe_emit_array_assignment(uint32_t id_lhs, uint32_t id_rhs);
	bool is_var_runtime_size_array(const SPIRVariable &var) const;
	uint32_t get_resource_array_size(const SPIRType &type, uint32_t id) const;

	void fix_up_shader_inputs_outputs();

	bool entry_point_is_vertex() const;
	bool entry_point_returns_stage_output() const;
	bool entry_point_requires_const_device_buffers() const;
	std::string func_type_decl(SPIRType &type, uint32_t id = 0);
	std::string entry_point_args_classic(bool append_comma);
	std::string entry_point_args_argument_buffer(bool append_comma);
	std::string entry_point_arg_stage_in();
	void entry_point_args_builtin(std::string &args);
	void entry_point_args_discrete_descriptors(std::string &args);
	void register_argument_buffer_runtime_array(SPIRVariable &var);
	std::string append_member_name(const std::string &qualifier, const SPIRType &type, uint32_t index);
	std::string ensure_valid_name(std::string name, std::string pfx);
	std::string to_sampler_expression(uint32_t id);
	std::string to_swizzle_expression(uint32_t id);
	// `as_scalar` selects the record's byte-range word (`.x`) rather than the
	// whole `spvDescMeta` record, for the callers that want a size and not a reference.
	std::string to_buffer_size_expression(uint32_t id, bool as_scalar = false);
	std::string to_sampler_record_param_name(uint32_t id);
	std::string to_sampler_record_expression(uint32_t id);
	bool is_sample_rate() const;
	bool is_intersection_query() const;
	bool is_ray_tracing_stage() const;
	bool is_intersection_function_stage() const;
	bool is_rt_embedded_any_hit_stage() const;
	static const char *rt_embedded_any_hit_params();
	void emit_ray_tracing_stage_prologue();
	void emit_intersection_function_stage_prologue();
	bool rt_var_in_entry_point(uint32_t var_id) const;
	uint32_t get_hit_attribute_variable_id() const;
	void emit_trace_ray_khr(const uint32_t *ops);
	bool is_direct_input_builtin(BuiltIn builtin);
	std::string builtin_qualifier(BuiltIn builtin);
	std::string builtin_type_decl(BuiltIn builtin, uint32_t id = 0);
	std::string built_in_func_arg(BuiltIn builtin, bool prefix_comma);
	std::string member_attribute_qualifier(const SPIRType &type, uint32_t index);
	std::string member_location_attribute_qualifier(const SPIRType &type, uint32_t index);
	std::string argument_decl(const SPIRFunction::Parameter &arg);
	const char *descriptor_address_space(uint32_t id, StorageClass storage, const char *plain_address_space) const;
	bool descriptor_has_thread_local_dynamic_offset_shadow(uint32_t id) const;
	std::string round_fp_tex_coords(std::string tex_coords, bool coord_is_fp);
	uint32_t get_metal_resource_index(SPIRVariable &var, SPIRType::BaseType basetype, uint32_t plane = 0);
	uint32_t get_member_location(uint32_t type_id, uint32_t index, uint32_t *comp = nullptr) const;
	uint32_t get_or_allocate_builtin_input_member_location(BuiltIn builtin,
	                                                       uint32_t type_id, uint32_t index, uint32_t *comp = nullptr);
	uint32_t get_or_allocate_builtin_output_member_location(BuiltIn builtin,
	                                                        uint32_t type_id, uint32_t index, uint32_t *comp = nullptr);

	uint32_t get_physical_tess_level_array_size(BuiltIn builtin) const;

	uint32_t get_physical_type_id_stride(TypeID type_id) const override;
	bool should_force_ptr_chain_pointer_arith(TypeID pointee_type_id, uint32_t requested_stride) const override;

	// MSL packing rules. These compute the effective packing rules as observed by the MSL compiler in the MSL output.
	// These values can change depending on various extended decorations which control packing rules.
	// We need to make these rules match up with SPIR-V declared rules.
	uint32_t get_declared_type_size_msl(TypeID type_id, const SPIRType *special_type, bool packed, bool row_major) const;
	uint32_t get_declared_type_array_stride_msl(TypeID type_id, const SPIRType *special_type, bool packed, bool row_major) const;
	uint32_t get_declared_type_matrix_stride_msl(TypeID type_id, const SPIRType *special_type, bool packed, bool row_major) const;
	uint32_t get_declared_type_alignment_msl(TypeID type_id, const SPIRType *special_type, bool packed, bool row_major) const;

	uint32_t get_declared_struct_member_size_msl(const SPIRType &struct_type, uint32_t index) const;
	uint32_t get_declared_struct_member_array_stride_msl(const SPIRType &struct_type, uint32_t index) const;
	uint32_t get_declared_struct_member_matrix_stride_msl(const SPIRType &struct_type, uint32_t index) const;
	uint32_t get_declared_struct_member_alignment_msl(const SPIRType &struct_type, uint32_t index) const;

	uint32_t get_declared_input_size_msl(const SPIRType &struct_type, uint32_t index) const;
	uint32_t get_declared_input_array_stride_msl(const SPIRType &struct_type, uint32_t index) const;
	uint32_t get_declared_input_matrix_stride_msl(const SPIRType &struct_type, uint32_t index) const;
	uint32_t get_declared_input_alignment_msl(const SPIRType &struct_type, uint32_t index) const;

	TypeID get_physical_member_type_id(const SPIRType &struct_type, uint32_t index) const;
	SPIRType get_presumed_input_type(const SPIRType &struct_type, uint32_t index) const;

	uint32_t get_declared_struct_size_msl(const SPIRType &struct_type) const;

	std::string to_component_argument(uint32_t id);
	struct StructArrayLayoutInfo
	{
		TypeID leaf_struct_id = 0;
		SmallVector<uint32_t> counts;
		SmallVector<uint32_t> strides;
		uint32_t inner_stride = 0;
		uint32_t prefix_bytes = 0;
		uint32_t full_padded_span = 0;
		bool all_sizes_literal = false;
		bool has_noncompact_outer_stride = false;

		uint32_t sub_prefix_from(size_t dim) const
		{
			uint32_t sub = 0;
			for (size_t k = dim + 1; k < counts.size(); k++)
				sub += (counts[k] - 1u) * strides[k];
			return sub;
		}
	};

	uint32_t to_original_member_index(const SPIRType &type, uint32_t sorted_idx) const;
	void sort_buffer_block_repacked_structs(const SmallVector<uint32_t> &scalar_layout_structs);
	void resolve_repacked_buffer_structs(const SmallVector<uint32_t> &scalar_layout_structs);
	void tighten_struct_for_budget_msl(SPIRType &s_type, uint32_t max_bytes, uint32_t depth = 0);
	uint32_t get_tail_trimmed_struct_array_size_msl(TypeID mbr_type_id) const;
	bool compute_struct_array_layout_info_from_type(TypeID array_type_id, uint32_t outer_stride_fallback,
	                                                StructArrayLayoutInfo &out) const;
	bool compute_struct_array_layout_info(const SPIRType &parent_type, uint32_t member_index,
	                                      StructArrayLayoutInfo &out) const;
	void settle_non_struct_members_msl(SPIRType &element_type);
	bool check_tail_trimmed_whole_array_pointer_escape(uint32_t id) const;
	bool is_access_chain_to_tail_trimmed_member(uint32_t ptr_id, StructArrayLayoutInfo *out_info = nullptr,
	                                            size_t *out_dim = nullptr) const;
	bool access_chain_traverses_tightly_packed_struct(uint32_t ptr_id) const;
	void note_address_of_packed_member_if_needed(uint32_t ptr_id);
	bool try_build_repacked_struct_composite_expression(const SPIRType &type, const uint32_t *elems, uint32_t length,
	                                                    bool is_constant_expr, bool is_replicated,
	                                                    std::string &out_inner_expr) override;
	void align_struct(SPIRType &ib_type, std::unordered_set<uint32_t> &aligned_structs);
	bool struct_member_overruns_next_offset(const SPIRType &type, uint32_t index, uint32_t spirv_offset,
	                                        uint32_t spirv_offset_next) const;
	void mark_scalar_layout_structs(const SPIRType &ib_type);
	void mark_struct_members_packed(const SPIRType &type);
	void ensure_member_packing_rules_msl(SPIRType &ib_type, uint32_t index);
	bool validate_member_packing_rules_msl(const SPIRType &type, uint32_t index) const;
	std::string get_variable_address_space(const SPIRVariable &argument);
	// Special case of get_variable_address_space which is only used for leaf functions.
	std::string get_leaf_argument_address_space(const SPIRVariable &argument);
	std::string get_type_address_space(const SPIRType &type, uint32_t id, bool argument = false);
	bool decoration_flags_signal_volatile(const Bitset &flags) const;
	bool decoration_flags_signal_coherent(const Bitset &flags) const;
	const char *to_restrict(uint32_t id, bool space);
	SPIRType &get_stage_in_struct_type();
	SPIRType &get_stage_out_struct_type();
	SPIRType &get_patch_stage_in_struct_type();
	SPIRType &get_patch_stage_out_struct_type();
	std::string get_tess_factor_struct_name();
	SPIRType &get_uint_type();
	uint32_t get_uint_type_id();
	void emit_atomic_func_op(uint32_t result_type, uint32_t result_id, const char *op, Op opcode,
	                         uint32_t mem_order_1, uint32_t mem_order_2, bool has_mem_order_2, uint32_t op0, uint32_t op1 = 0,
	                         bool op1_is_pointer = false, bool op1_is_literal = false, uint32_t op2 = 0);
	const char *get_memory_order(uint32_t spv_mem_sem);
	// Options::memory_model_fences — see that option for the whole rule.
	void emit_atomic_order_fence(uint32_t ptr, uint32_t id_mem_scope, uint32_t id_mem_sem_1, uint32_t id_mem_sem_2,
	                             bool before);
	void emit_texel_order_fence(const uint32_t *image_operands, uint32_t length, uint32_t flag);
	bool emit_memory_model_fence(const std::string &mem_flags, uint32_t mem_scope);
	void add_pragma_line(const std::string &line, bool recompile_on_unique);
	void add_typedef_line(const std::string &line);
	void emit_barrier(uint32_t id_exe_scope, uint32_t id_mem_scope, uint32_t id_mem_sem);
	bool emit_array_copy(const char *expr, uint32_t lhs_id, uint32_t rhs_id,
	                     StorageClass lhs_storage, StorageClass rhs_storage) override;
	void build_implicit_builtins();
	uint32_t build_constant_uint_array_pointer();
	// The same, with the 8-byte `spvDescMeta` record as its element.
	uint32_t build_constant_desc_meta_array_pointer();
	uint32_t build_uint2_array_pointer_type();
	uint32_t build_constant_uint2_array_pointer();
	void emit_entry_point_declarations() override;
	bool uses_explicit_early_fragment_test();

	uint32_t builtin_frag_coord_id = 0;
	uint32_t builtin_sample_id_id = 0;
	uint32_t builtin_sample_mask_id = 0;
	uint32_t builtin_helper_invocation_id = 0;
	uint32_t builtin_vertex_idx_id = 0;
	uint32_t builtin_base_vertex_id = 0;
	uint32_t builtin_instance_idx_id = 0;
	uint32_t builtin_base_instance_id = 0;
	uint32_t builtin_view_idx_id = 0;
	uint32_t builtin_layer_id = 0;
	uint32_t builtin_invocation_id_id = 0;
	uint32_t builtin_primitive_id_id = 0;
	uint32_t builtin_subgroup_invocation_id_id = 0;
	uint32_t builtin_subgroup_size_id = 0;
	uint32_t builtin_dispatch_base_id = 0;
	uint32_t builtin_stage_input_size_id = 0;
	uint32_t builtin_local_invocation_index_id = 0;
	uint32_t builtin_workgroup_size_id = 0;
	uint32_t deferred_wg_size_const_id = 0;
	uint32_t builtin_mesh_primitive_indices_id = 0;
	uint32_t builtin_mesh_sizes_id = 0;
	uint32_t builtin_mesh_object_id = 0;
	uint32_t builtin_task_grid_id = 0;
	uint32_t builtin_frag_depth_id = 0;
	uint32_t swizzle_buffer_id = 0;
	uint32_t buffer_size_buffer_id = 0;
	// The vertex-input bounds table (Options::vertex_input_robustness).
	uint32_t vertex_bounds_buffer_id = 0;
	uint32_t sampler_records_buffer_id = 0;
	uint32_t robust_zero_buffer_id = 0;
	uint32_t view_mask_buffer_id = 0;
	uint32_t draw_index_buffer_id = 0;
	uint32_t dynamic_offsets_buffer_id = 0;
	uint32_t uint_type_id = 0;
	uint32_t shared_uint_type_id = 0;
	uint32_t meshlet_type_id = 0;
	uint32_t argument_buffer_padding_buffer_type_id = 0;
	uint32_t argument_buffer_padding_image_type_id = 0;
	uint32_t argument_buffer_padding_sampler_type_id = 0;

	bool does_shader_write_sample_mask = false;
	bool frag_shader_needs_discard_checks = false;

	void cast_to_variable_store(uint32_t target_id, std::string &expr, const SPIRType &expr_type) override;
	void cast_from_variable_load(uint32_t source_id, std::string &expr, const SPIRType &expr_type) override;
	void emit_store_statement(uint32_t lhs_expression, uint32_t rhs_expression) override;

	void analyze_sampled_image_usage();
	void analyze_workgroup_variables();
	bool has_constop_local_size_id() const;
	bool is_task_emit_helper_tail_only(uint32_t func_id);
	enum class DevicePointerQualifier : uint8_t
	{
		Volatile,
		Coherent,
		NonWritable
	};

	struct DevicePointerAnalysisContext
	{
		SmallVector<uint32_t> target_funcs;
		std::unordered_map<uint32_t, uint32_t> ssa_type_id;
		std::unordered_map<uint32_t, const Instruction *> def_inst;
		std::unordered_map<uint32_t, SmallVector<uint32_t>> fn_return_values;
		std::unordered_map<uint32_t, SmallVector<uint32_t>> phi_incoming;
	};

	void build_device_pointer_analysis_context(DevicePointerAnalysisContext &ctx, bool include_all_functions) const;
	uint32_t resolve_analyzed_id_type_id(const DevicePointerAnalysisContext &ctx, uint32_t id) const;
	const SPIRType *resolve_analyzed_id_type(const DevicePointerAnalysisContext &ctx, uint32_t id) const;
	bool is_target_device_ptr_or_array_type(const SPIRType *t, StorageClass target_sc) const;
	bool is_target_device_holder_type(const SPIRType *t, StorageClass target_sc) const;
	void propagate_device_pointer_qualifier(const DevicePointerAnalysisContext &ctx,
	                                        StorageClass target_sc,
	                                        DevicePointerQualifier qual,
	                                        const std::unordered_set<uint32_t> &seed_only_ids,
	                                        std::unordered_set<uint32_t> &derived_ids,
	                                        std::unordered_set<uint64_t> &struct_member_keys,
	                                        const std::unordered_set<uint32_t> *forbid_ids = nullptr,
	                                        const std::unordered_set<uint64_t> *forbid_mbrs = nullptr,
	                                        bool enable_holder_call_and_copymem = true,
	                                        bool resolve_extract_by_type_id = true);
	bool has_propagated_device_pointer_qualifiers(uint32_t id) const;
	void analyze_physical_storage_buffer_immutability();
	void analyze_storage_buffer_pointer_qualifiers();
	void analyze_physical_storage_buffer_alignment();
	void pack_psb_struct_for_max_alignment(SPIRType &type, uint32_t max_align,
	                                       std::unordered_map<uint32_t, uint32_t> &visited_align);
	std::unordered_map<uint32_t, uint32_t> psb_struct_max_align;
	void analyze_aliased_structs();
	void mark_struct_may_alias_recursive(uint32_t type_id, std::unordered_set<uint32_t> &visited);
	std::unordered_set<uint32_t> discrete_aliased_launder_vars;
	SmallVector<uint32_t> discrete_launder_emitted;

	// Large-UBO constant -> const device demotion analysis (run once per compile() before recompile loop).
	uint32_t user_interface_limit_id = 0;
	std::unordered_set<uint32_t> demoted_device_ubo_vars;
	std::unordered_set<uint32_t> demoted_device_ubo_ids;
	struct UniformBlockLoadPressureResult
	{
		std::unordered_map<uint32_t, uint32_t> uf_parent;
		std::unordered_set<uint32_t> poisoned_reps;
		std::unordered_map<uint32_t, std::unordered_set<uint32_t>> rep_roots;
		std::unordered_map<uint32_t, uint32_t> accessed_member_bytes;
		std::unordered_map<uint32_t, uint32_t> weighted_loads;

		uint32_t uf_find(uint32_t x) const
		{
			auto it = uf_parent.find(x);
			if (it == end(uf_parent))
				return x;
			uint32_t r = x;
			while (true)
			{
				auto rit = uf_parent.find(r);
				if (rit == end(uf_parent) || rit->second == r)
					break;
				r = rit->second;
			}
			return r;
		}
	};
	void analyze_uniform_block_load_pressure(const std::vector<uint32_t> &candidate_vars,
	                                         bool require_single_root_in_class,
	                                         bool track_array_indices,
	                                         UniformBlockLoadPressureResult &out) const;
	void analyze_large_ubo_device_demotion();
	void propagate_const_device_iub_callee_params();
	bool is_demoted_device_ubo_id(uint32_t id, const SPIRVariable *var = nullptr) const;

	bool access_chain_needs_stage_io_builtin_translation(uint32_t base) override;
	bool access_chain_target_is_native_c_array(uint32_t base, const SPIRType *type,
	                                           bool offset_member, bool deref_base) const override;
	bool access_chain_base_requires_const_device(uint32_t base, StorageClass effective_storage) const;
	bool prepare_access_chain_for_scalar_access_impl(std::string &expr, const SPIRType &type,
	                                                 bool &is_packed, const std::string &addr_space);
	bool prepare_access_chain_for_scalar_access(std::string &expr, const SPIRType &type, StorageClass storage,
	                                            bool &is_packed) override;
	bool prepare_access_chain_for_scalar_access(std::string &expr, const SPIRType &type, StorageClass storage,
	                                            bool &is_packed, uint32_t base, bool member_volatile = false,
	                                            bool member_coherent = false) override;
	void fix_up_interpolant_access_chain(const uint32_t *ops, uint32_t length);
	bool check_physical_type_cast(std::string &expr, const SPIRType *type, uint32_t physical_type) override;

	bool emit_tessellation_access_chain(const uint32_t *ops, uint32_t length);
	bool emit_tessellation_io_load(uint32_t result_type, uint32_t id, uint32_t ptr);
	bool is_out_of_bounds_tessellation_level(uint32_t id_lhs);

	void ensure_builtin(StorageClass storage, BuiltIn builtin);

	void mark_implicit_builtin(StorageClass storage, BuiltIn builtin, uint32_t id);

	std::string convert_to_f32(const std::string &expr, uint32_t components);

	Options msl_options;
	std::string rt_embedded_any_hit_name;
	bool rt_software_traversal = false;   // see set_rt_software_traversal
	std::set<SPVFuncImpl> spv_function_implementations;
	// Must be ordered to ensure declarations are in a specific order.
	std::map<LocationComponentPair, MSLShaderInterfaceVariable> inputs_by_location;
	std::unordered_map<uint32_t, MSLShaderInterfaceVariable> inputs_by_builtin;
	std::map<LocationComponentPair, MSLShaderInterfaceVariable> outputs_by_location;
	std::unordered_map<uint32_t, MSLShaderInterfaceVariable> outputs_by_builtin;
	std::unordered_set<uint32_t> location_inputs_in_use;
	std::unordered_set<uint32_t> location_inputs_in_use_fallback;
	std::unordered_set<uint32_t> location_outputs_in_use;
	std::unordered_set<uint32_t> location_outputs_in_use_fallback;
	std::unordered_map<uint32_t, uint32_t> fragment_output_components;
	std::unordered_map<uint32_t, uint32_t> builtin_to_automatic_input_location;
	std::unordered_map<uint32_t, uint32_t> builtin_to_automatic_output_location;
	std::vector<std::string> pragma_lines;
	std::vector<std::string> typedef_lines;
	SmallVector<uint32_t> vars_needing_early_declaration;
	std::unordered_set<uint32_t> constant_macro_ids;

	std::unordered_map<StageSetBinding, std::pair<MSLResourceBinding, bool>, InternalHasher> resource_bindings;
	std::unordered_map<StageSetBinding, uint32_t, InternalHasher> resource_arg_buff_idx_to_binding_number;

	uint32_t next_metal_resource_index_buffer = 0;
	uint32_t next_metal_resource_index_texture = 0;
	uint32_t next_metal_resource_index_sampler = 0;
	// Intentionally uninitialized, works around MSVC 2013 bug.
	uint32_t next_metal_resource_ids[kMaxArgumentBuffers];

	VariableID stage_in_var_id = 0;
	VariableID stage_out_var_id = 0;
	VariableID patch_stage_in_var_id = 0;
	VariableID patch_stage_out_var_id = 0;
	VariableID stage_in_ptr_var_id = 0;
	VariableID stage_out_ptr_var_id = 0;
	VariableID tess_level_inner_var_id = 0;
	VariableID tess_level_outer_var_id = 0;
	VariableID mesh_out_per_vertex = 0;
	VariableID mesh_out_per_primitive = 0;
	MeshOutputDirectPlan mesh_direct_plan;
	uint32_t mesh_direct_tmp_counter = 0;
	std::unordered_map<uint32_t, DirectChainIndex> direct_chain_index_expr;
	std::unordered_map<uint32_t, ActiveDirectPacketEmit> active_direct_vertex_packets;
	std::unordered_map<uint32_t, ActiveDirectPacketEmit> active_direct_primitive_packets;
	std::unordered_map<uint32_t, ActiveDirectDiamondEmit> active_direct_diamonds;
	uint32_t builtin_mesh_did_set_outputs_id = 0;
	uint32_t builtin_mesh_direct_prim_count_id = 0;
	std::unordered_map<uint32_t, SmallVector<StageIOLeafStep>> stage_io_leaf_paths;
	SmallVector<StageIOLeafStep> active_stage_io_leaf_steps;
	uint32_t next_stage_io_leaf_uid = 1;
	uint32_t cached_uint_vec_type_ids[4] = {};
	uint32_t record_stage_io_leaf_path(SPIRType &ib_type, uint32_t ib_mbr_idx,
	                                   const SmallVector<StageIOLeafStep> &steps);
	bool is_i64_stage_io_leaf(const SPIRType &type, StorageClass storage) const;
	uint32_t get_or_create_uint_vec_type_id(uint32_t vecsize);
	std::string format_i64_pack_slot(const SPIRType &orig_t, const std::string &val_expr, uint32_t half_idx) const;
	std::string format_i64_unpack_expr(const SPIRType &orig_t, const std::string &lo_expr, uint32_t lo_vecsize,
	                                   const std::string &hi_expr, uint32_t hi_vecsize);
	void add_i64_split_leaf_to_interface_block(StorageClass storage, const std::string &ib_var_ref, SPIRType &ib_type,
	                                           SPIRVariable &var, uint32_t orig_leaf_type_id,
	                                           const std::string &base_mbr_name, const std::string &local_var_suffix,
	                                           bool use_var_name_prefix, uint32_t locn, uint32_t comp, bool has_locn,
	                                           bool is_per_vertex, bool emit_local_fixups, uint32_t var_mbr_idx,
	                                           bool has_var_mbr_idx);
	std::unordered_map<uint32_t, std::unordered_set<std::string>> synthesized_struct_member_names;
	std::unordered_set<std::string> hoisted_argbuf_ptr_names;
	VariableID stage_out_masked_builtin_type_id = 0;

	// Handle HLSL-style 0-based vertex/instance index.
	enum class TriState
	{
		Neutral,
		No,
		Yes
	};
	TriState needs_base_vertex_arg = TriState::Neutral;
	TriState needs_base_instance_arg = TriState::Neutral;

	bool has_sampled_images = false;
	bool builtin_declaration = false; // Handle HLSL-style 0-based vertex/instance index.

	bool is_using_builtin_array = false; // Force the use of C style array declaration.
	bool force_spv_unsafe_array = false; // Override force_native_arrays for PSB array pointees.
	bool using_builtin_array() const;

	bool is_rasterization_disabled = false;
	bool synthesized_implicit_position = false;
	bool forced_position_invariant = false;
	bool should_force_position_invariant() const;
	bool should_force_position_invariant_store() const override { return should_force_position_invariant(); }
	bool has_descriptor_side_effects_buffer = false;
	bool capture_output_to_buffer = false;
	bool needs_swizzle_buffer_def = false;
	bool used_swizzle_buffer = false;
	bool added_builtin_tess_level = false;
	bool needs_local_invocation_index = false;
	bool needs_subgroup_invocation_id = false;
	bool needs_subgroup_size = false;
	// Monotonic per-compile() flags (never cleared in reset()) gating 64-bit subgroup overloads
	// so 32-bit shaders pay zero MSL/AIR overhead.
	bool has_64bit_subgroup_op = false;
	bool has_64bit_subgroup_all_equal = false;
	bool needs_sample_id = false;
	bool needs_helper_invocation = false;
	bool needs_workgroup_zero_init = false;
	bool needs_point_size_output = false;
	bool writes_to_depth = false;
	bool writes_to_point_size = false;
	// (TaskPayloadWorkgroupEXT atomics -> threadgroup shadow + copy-out before EmitMeshTasksEXT)
	// and (dynamic mesh_slab_spec_id + unused TaskPayloadWorkgroupEXT demotion).
	bool task_payload_shadow_active = false;
	bool task_payload_shadow_uses_parallel_copy = false;
	uint32_t task_payload_var_id = 0;
	uint32_t spv_task_payload_out_id = 0;
	uint32_t mesh_slab_spec_id = 0;
	std::unordered_set<uint32_t> isolated_payload_types;
	std::unordered_map<uint32_t, uint32_t> wrapped_task_payload_wrap_type;
	std::unordered_set<uint32_t> demoted_mesh_slab_payload_vars;
	std::unordered_set<uint32_t> demoted_mesh_slab_payload_referenced;
	std::string qual_pos_var_name;
	std::string qual_viewport_idx_var_name;
	std::string stage_in_var_name = "in";
	std::string stage_out_var_name = "out";
	std::string patch_stage_in_var_name = "patchIn";
	std::string patch_stage_out_var_name = "patchOut";
	std::string sampler_name_suffix = "Smplr";
	std::string swizzle_name_suffix = "Swzl";
	std::string sampler_record_name_suffix = "Rec";
	std::string buffer_size_name_suffix = "BufferSize";
	std::string plane_name_suffix = "Plane";
	std::string input_wg_var_name = "gl_in";
	std::string input_buffer_var_name = "spvIn";
	std::string output_buffer_var_name = "spvOut";
	std::string patch_input_buffer_var_name = "spvPatchIn";
	std::string patch_output_buffer_var_name = "spvPatchOut";
	std::string tess_factor_buffer_var_name = "spvTessLevel";
	std::string index_buffer_var_name = "spvIndices";
	Op previous_instruction_opcode = OpNop;

	// One transform-feedback capture per xfb-decorated output (or block member)
	// in the stage-out interface. expr is the final MSL lvalue of the output ("out.foo").
	// matrix_stride is 0 for scalar/vector entries; a matrix entry stores column-major,
	// each column at offset + col*matrix_stride.
	static constexpr uint32_t kMaxXfbBuffers = 4; // mirrors MoltenVK's maxTransformFeedbackBuffers / D3D11 SO slots
	struct XfbCaptureEntry
	{
		std::string expr;
		uint32_t type_id;
		uint32_t xfb_buffer;
		uint32_t xfb_stride;
		uint32_t offset;
		uint32_t matrix_stride;
	};
	SmallVector<XfbCaptureEntry> xfb_capture_entries;
	bool needs_xfb_capture() const { return msl_options.capture_xfb_outputs && !xfb_capture_entries.empty(); }

	// The MSL lvalue and length of the raster stage-out [[clip_distance]] array
	// member, recorded where it is declared — consumed by the end-of-main cull saturation hook
	// (Options::cull_clip_saturate_first/_end).
	std::string cull_sat_clip_expr;
	uint32_t cull_sat_clip_len = 0;
	void collect_xfb_capture(const SPIRVariable &var, uint32_t block_type_id, int32_t block_mbr_idx, uint32_t type_id,
	                         const std::string &qual_var_name, uint32_t xfb_buffer_offset = 0);
	uint64_t xfb_capture_tight_span(uint32_t type_id, const std::string &qual_var_name);
	bool collect_merged_clip_xfb_capture(const SPIRVariable &var, uint32_t block_type_id, uint32_t block_mbr_idx,
	                                     uint32_t type_id, const std::string &qual_var_name);
	void throw_on_unsupported_xfb_output(const SPIRVariable &var, uint32_t block_type_id, int32_t block_mbr_idx,
	                                     const char *shape);
	void emit_xfb_capture_stores();

	// Must be ordered since declaration is in a specific order.
	std::map<uint32_t, MSLConstexprSampler> constexpr_samplers_by_id;
	std::unordered_map<SetBindingPair, MSLConstexprSampler, InternalHasher> constexpr_samplers_by_binding;
	const MSLConstexprSampler *find_constexpr_sampler(uint32_t id) const;

	std::unordered_set<uint32_t> buffers_requiring_array_length;

	// The byte offset, inside its descriptor's bound
	// range, that an access-chain result points at, plus the buffer variable whose
	// `sizeBytes` bounds it. Recorded when the chain is emitted — the offset string is
	// built from the index expressions at exactly the point where the chain builds its
	// own, so the two have the same validity lifetime — and consumed at the load or store.
	struct MSLRobustBufferBound
	{
		uint32_t var_id = 0;        // the backing buffer variable
		std::string offset;         // byte offset expression, relative to the descriptor's base
		std::string desc_index;     // descriptor-ARRAY index expression; empty when the binding
		                            // holds a single descriptor.  The metadata array carries one
		                            // record per array element, so the record is selected by this.
		uint32_t matrix_stride = 0; // the strides in force at the end of the chain, so the
		uint32_t array_stride = 0;  // accessed extent is computed from the SPIR-V layout
		bool need_transpose = false; // the chain ended inside a ROW-MAJOR matrix, whose physical
		                             // extent is strided across the stored rows rather than
		                             // contiguous (robust_buffer_access_byte_size handles it)
		// The bound's size word, when it does NOT come from a descriptor's
		// metadata record.  Two producers: a pointer FUNCTION PARAMETER, whose caller passes the
		// bytes remaining from the pointer (so the callee's own size word is that parameter and
		// `offset` restarts at 0), and an INLINE UNIFORM BLOCK inlined into the argument buffer,
		// whose extent is a compile-time constant.  Empty means the ordinary descriptor path.
		std::string size_override;
		bool has_wide_index = false;
		bool ends_at_vector_component = false;
		bool has_signed_ptr_offset = false;
		uint32_t dynamic_term_count = 0;
		std::string single_u32_dyn_index_expr; // non-empty iff offset == ulong(uint32_expr) * single_u32_dyn_stride
		uint32_t single_u32_dyn_stride = 0;
	};
	std::unordered_map<uint32_t, MSLRobustBufferBound> robust_buffer_bounds;
	// The pointer whose store is already inside its bounds guard, so the recursive call that
	// emits the store itself does not wrap it a second time.
	uint32_t robust_buffer_store_guarded = 0;
	// A buffer access this compiler must clamp but cannot bound exactly.  Throws.
	[[noreturn]] void robust_buffer_access_reject(const char *what) const;
	// True when `var` is a buffer whose accesses robust_buffer_access must bound.
	bool robust_buffer_access_applies(const SPIRVariable &var) const;
	// True when `id` is a pointer into PhysicalStorageBuffer memory: not a descriptor
	// access, so neither bounded nor refused.
	bool robust_buffer_access_is_physical_storage(uint32_t id) const;
	// True when `var` is an inline uniform block, whose descriptor carries no metadata record.
	bool robust_buffer_is_inline_uniform_block(const SPIRVariable &var) const;
	// Records the bound for an access-chain result; called before the chain is emitted.
	void register_robust_buffer_access_chain(const uint32_t *ops, uint32_t length, spv::Op opcode);
	// Carries a bound across an OpCopyObject of a pointer.
	void register_robust_buffer_copy_object(uint32_t result_id, uint32_t src_id);
	// The byte extent an access of `type` covers, from the SPIR-V layout decorations.
	uint32_t robust_buffer_access_byte_size(const SPIRType &type, uint32_t matrix_stride,
	                                        uint32_t array_stride, bool need_transpose);
	// A zero of the given type, spelled out (see the definition for why not
	// to_zero_initialized_expression).
	std::string robust_buffer_zero_expression(uint32_t type_id);
	std::string robust_buffer_zero_expression_type(const SPIRType &type);
	// Zeros into a value the backend cannot assign in one expression — the
	// out-of-bounds arm of a load the backend lowers into an array COPY.
	void robust_buffer_emit_zero_fill(const std::string &lhs, const SPIRType &type, uint32_t depth);
	// VARIABLE POINTERS.  A pointer this compiler cannot resolve to
	// one compile-time access chain carries its bound as ONE `uint` — the bytes still reachable
	// from it — exactly the word robustBufferAccess2 already threads to a pointer function PARAMETER.  Four
	// producers, all legal only with the `VariablePointers` /`VariablePointersStorageBuffer`
	// capability, which THIS driver advertises (MVKDevice.mm:255-256): an OpSelect, an OpPhi, a
	// local that HOLDS a pointer, and a function that RETURNS one.
	void register_robust_buffer_pointer_select(uint32_t result_id, uint32_t cond, uint32_t a, uint32_t b);
	// True when `var` is a LOCAL holding a bounded pointer rather than being a descriptor.
	bool robust_buffer_pointer_variable_applies(const SPIRVariable &var) const;
	void emit_local_variable_side_declarations(SPIRFunction &func) override;
	void emit_hoisted_temporary_side_declarations(uint32_t type_id, uint32_t id) override;
	void emit_phi_side_assignment(const SPIRBlock::Phi &phi) override;
	void append_function_call_return_bound(const SPIRFunction &callee, uint32_t call_result_id,
	                                       SmallVector<std::string> &arglist) override;
	void emit_return_value_side_assignment(uint32_t value_id) override;
	bool function_returns_sampled_image_sampler(const SPIRFunction &func) const;
	bool function_returns_sampled_image_swizzle(const SPIRFunction &func) const;
	bool type_can_return_array(const SPIRType &type) const override;
	bool is_pointer_to_native_array(const SPIRType &type, uint32_t depth = 0) const;
	bool array_lvalue_is_spv_unsafe_array(uint32_t id, const SPIRType &type) const;
	bool type_is_pointer_holder_struct(const SPIRType &type) const;
	std::string post_pointer_var_qualifiers(uint32_t id) const;
	std::string format_pointer_to_native_array_decl(const SPIRType &type, const std::string &declarator_inner,
	                                                uint32_t id, bool emit_post_var_quals = true);
	void apply_struct_member_device_ptr_quals(uint32_t struct_type_id, uint32_t member_index,
	                                          const SPIRType &declared_type, std::string &target_decl) const;
	bool loop_initializer_requires_standalone_decl(const SPIRVariable &var) override;
	bool ssbo_expr_decl_has_qual(uint32_t pid, const char *qual, uint32_t depth = 0);
	bool ssbo_ptr_expr_has_msl_volatile_decl(uint32_t pid, const SPIRType &ptype);
	bool is_psb_spv_unsafe_array_expr(uint32_t id, bool allow_ptr_array = false) const;
	void seed_robust_pointer_bound_strides(const SPIRType &ptr_type, MSLRobustBufferBound &bound) const;
	std::unordered_map<uint32_t, uint32_t> undef_opaque_ids;
	uint32_t resolve_undef_opaque_id(uint32_t id) const;
	// The companion assignment that goes with a store INTO such a local.
	void robust_buffer_store_pointer_bound(uint32_t lhs, uint32_t rhs);
	// True when this function's return value is a bounded pointer, so it carries the out-parameter.
	bool robust_buffer_function_returns_bound(const SPIRFunction &func) const;
	// variable id -> the name of its companion `uint`, for the locals that HOLD a pointer.  A phi
	// is not in here: its own id IS the value's id, so its bound lives in `robust_buffer_bounds`.
	std::unordered_map<uint32_t, std::string> robust_buffer_pointer_var_bounds;
	// The `sizeBytes` word of the descriptor this bound goes through.
	std::string robust_buffer_size_expression(const MSLRobustBufferBound &bound);
	// A pointer parameter's descriptor identity is threaded through the
	// call as ONE extra `uint` argument — the bytes still reachable from the pointer — so the
	// callee bounds its accesses against the caller's descriptor without knowing which one it is.
	// True when this parameter is a pointer into a bounded buffer class and therefore carries one.
	bool robust_buffer_param_needs_bound(const SPIRFunction::Parameter &arg) const;
	// The name of that extra argument, derived from the parameter's own name.
	std::string robust_buffer_param_bound_name(uint32_t arg_id);
	// The value the CALLER passes for it: the bytes from `id` to the end of its descriptor.
	std::string robust_buffer_call_bound_expression(uint32_t id);
	// The byte extent of an inline uniform block inlined into the argument buffer.
	uint32_t robust_buffer_inline_uniform_block_size(const SPIRVariable &var);
	// Vertex-input robustness.  True when this entry point is a vertex
	// shader whose stage-in attributes must be re-checked against the Vulkan binding range.
	bool vertex_input_robustness_applies() const;
	// A stage-in member this compiler cannot bound exactly.  Throws.
	[[noreturn]] void vertex_input_robustness_reject(const char *what) const;
	// A ray-tracing stage-control op (`op`) must be emitted in the entry point.
	// Throws when the function being emitted is a helper; returns otherwise.
	void rt_stage_control_require_entry(const char *op) const;
	// Emits the whole guard block at the very top of the vertex entry point.
	void emit_vertex_input_robustness_guards();
	// A `constant uint4*` implicit-buffer pointer variable, for the bounds table.
	uint32_t build_constant_uint4_array_pointer();

	static constexpr uint32_t kMaxHoistedEntryPointers = 8;
	static constexpr uint32_t kMaxHoistedArgbufPointers = 24;
	static constexpr uint32_t kMaxHoistedConstUboLoads = 32;
	static constexpr uint32_t kMaxHoistedConstUboLoadsWithBarrierOrRQ = 16;
	struct HoistedUniformBDAPtr
	{
		uint32_t result_type = 0;
		uint32_t result_id = 0;
		std::string var_name;
		std::string init_expr;
		bool needs_init_refresh = false;
	};
	std::unordered_map<uint32_t, std::string> cached_argbuf_orig_exprs;
	std::unordered_set<uint32_t> overlapping_argbuf_target_vars;
	std::unordered_set<uint32_t> func_blocks_pointer_hoist;
	std::unordered_set<uint32_t> func_blocks_argbuf_ptr_hoist;
	std::unordered_set<uint32_t> func_has_barrier;
	std::unordered_set<uint32_t> func_may_hard_abort;
	std::unordered_map<uint32_t, SmallVector<uint32_t>> func_caller_edges;
	std::unordered_set<uint32_t> functions_needing_robust_zero_buf;
	std::unordered_set<uint32_t> written_descriptor_vars;
	std::unordered_set<uint64_t> written_descriptor_set_bindings;
	std::unordered_set<uint32_t> entry_unconditional_blocks;
	std::unordered_set<uint32_t> entry_unconditional_sets;
	SmallVector<uint32_t> entry_spine_blocks;
	std::unordered_map<uint32_t, uint32_t> set_hoist_spine_idx;
	std::unordered_map<uint32_t, uint32_t> entry_var_min_spine_idx;
	std::unordered_map<uint32_t, uint32_t> post_guard_buffer_size_block;
	std::unordered_map<uint32_t, SmallVector<uint32_t>> post_guard_buffer_size_vars_by_block;
	struct PostGuardArgbufHoist
	{
		uint32_t var_id = 0;
		uint32_t buf_var_id = 0;
		std::string mbr_name;
		std::string ptr_name;
		bool in_loop = false;
	};
	std::unordered_map<uint32_t, SmallVector<PostGuardArgbufHoist>> post_guard_argbuf_hoists_by_block;
	std::unordered_map<uint32_t, uint32_t> entry_descriptor_access_counts;
	std::unordered_set<uint32_t> entry_descriptor_in_loop;
	std::unordered_set<uint32_t> entry_uniform_bda_candidates;
	std::unordered_map<uint32_t, std::string> hoisted_uniform_bda_ptrs;
	std::vector<HoistedUniformBDAPtr> hoisted_uniform_bda_inits;
	bool pending_bda_hoist_recompile = false;
	uint32_t hoisted_argbuf_count = 0;
	const SPIRVariable *maybe_get_backing_variable_const(uint32_t chain) const;
	uint32_t resolve_canonical_descriptor_var_id(uint32_t vid) const;
	void collect_static_root_vars(uint32_t id, const std::unordered_map<uint32_t, const Instruction *> &defs,
	                              SmallVector<uint32_t> &out_vars, bool &out_unresolved,
	                              const std::unordered_map<uint32_t, SmallVector<uint32_t>> *phi_defs = nullptr) const;
	bool block_has_early_abort(const SPIRBlock &blk) const;
	bool region_cleanly_reaches_merge(const CFG &cfg, uint32_t header_id, uint32_t merge_id) const;
	bool must_access_set_from_block(uint32_t start_block, uint64_t token,
	                                const std::unordered_map<uint32_t, std::unordered_set<uint64_t>> &block_must_tokens,
	                                const std::unordered_map<uint32_t, bool> &block_hard_inblock_exit) const;
	void build_entry_spine_blocks(std::unordered_map<uint32_t, uint32_t> &out_block_spine_idx);
	bool should_scalarize_buffer_size(uint32_t id) const;
	void analyze_occupancy_pointer_hoist_safety();
	void emit_entry_spine_block_prologue(SPIRBlock &block) override;
	void emit_scalar_buffer_size_decl_or_inline(uint32_t var_id);
	bool is_uniform_immutable_bda_def(uint32_t val_id, uint32_t load_depth,
	                                  const std::unordered_map<uint32_t, const Instruction *> &defs,
	                                  std::unordered_set<uint32_t> &visiting,
	                                  bool allow_nonwritable_ssbo, bool &out_uses_descriptor) const;
	void emit_hoisted_uniform_bda_declarations();
	bool try_capture_uniform_bda_hoist(uint32_t result_type, uint32_t result_id,
	                                   const std::string &init_expr, std::string &out_ptr_name,
	                                   bool expr_is_dummy = false);
	struct ImmutableRobustLoadKey
	{
		uint32_t var_id = 0;
		std::string desc_index;
		std::string offset;
		uint32_t result_type = 0;
		uint32_t expr_vecsize = 0;
		bool is_packed = false;
		bool is_remapped = false;
		bool untranspose_here = false;
		bool relaxed_precision = false;
	};
	struct ImmutableRobustLoadEntry
	{
		ImmutableRobustLoadKey key;
		uint32_t temp_id = 0;
		uint32_t block_id = 0;
		bool is_persistent = false;
		bool at_func_top_scope = false;
	};
	std::vector<ImmutableRobustLoadEntry> immutable_robust_load_cache;
	struct BlockRobustRemKey
	{
		uint32_t var_id = 0;
		std::string desc_index;
		std::string size_override;
		std::string exact_base_key;
	};
	struct BlockRobustRemEntry
	{
		BlockRobustRemKey key;
		std::string rem_var_name;
	};
	std::vector<BlockRobustRemEntry> block_robust_rem_cache;
	std::unordered_set<uint32_t> block_rem_eligible_load_ids;
	uint32_t block_robust_rem_uid = 0;
	void clear_block_robust_rem_cache();
	struct ConstUboHoistKey
	{
		uint32_t var_id = 0;
		uint32_t offset_bytes = 0;
		uint32_t result_type = 0;
		uint32_t expr_vecsize = 0;
		bool is_packed = false;
		bool is_remapped = false;
		bool untranspose_here = false;
		bool ptr_relaxed_precision = false;
		bool result_relaxed_precision = false;
		bool operator==(const ConstUboHoistKey &o) const
		{
			return var_id == o.var_id && offset_bytes == o.offset_bytes && result_type == o.result_type &&
			       expr_vecsize == o.expr_vecsize && is_packed == o.is_packed && is_remapped == o.is_remapped &&
			       untranspose_here == o.untranspose_here &&
			       ptr_relaxed_precision == o.ptr_relaxed_precision &&
			       result_relaxed_precision == o.result_relaxed_precision;
		}
	};
	struct ConstUboHoistKeyHash
	{
		size_t operator()(const ConstUboHoistKey &k) const noexcept
		{
			size_t h = std::hash<uint32_t>{}(k.var_id);
			h ^= std::hash<uint32_t>{}(k.offset_bytes) + 0x9e3779b9 + (h << 6) + (h >> 2);
			h ^= std::hash<uint32_t>{}(k.result_type) + 0x9e3779b9 + (h << 6) + (h >> 2);
			h ^= std::hash<uint32_t>{}(k.expr_vecsize) + 0x9e3779b9 + (h << 6) + (h >> 2);
			uint32_t bits = (uint32_t(k.is_packed) << 0) | (uint32_t(k.is_remapped) << 1) |
			                (uint32_t(k.untranspose_here) << 2) |
			                (uint32_t(k.ptr_relaxed_precision) << 3) |
			                (uint32_t(k.result_relaxed_precision) << 4);
			h ^= std::hash<uint32_t>{}(bits) + 0x9e3779b9 + (h << 6) + (h >> 2);
			return h;
		}
	};
	struct ConstUboHoistCandidate
	{
		ConstUboHoistKey key;
		uint32_t count = 0;
		SmallVector<uint32_t> load_ids;
	};
	struct HoistedConstUboLoad
	{
		ConstUboHoistKey key;
		uint32_t result_type = 0;
		uint32_t result_id = 0;
		std::string var_name;
		std::string init_expr;
		bool needs_init_refresh = false;
	};
	std::vector<ConstUboHoistCandidate> raw_entry_const_ubo_candidates;
	std::unordered_set<ConstUboHoistKey, ConstUboHoistKeyHash> entry_const_ubo_hoist_candidates;
	std::unordered_set<uint32_t> entry_const_ubo_hoist_result_ids;
	std::unordered_map<ConstUboHoistKey, std::string, ConstUboHoistKeyHash> hoisted_const_ubo_loads;
	std::vector<HoistedConstUboLoad> hoisted_const_ubo_inits;
	bool pending_const_ubo_hoist_recompile = false;
	bool is_entry_const_ubo_hoist_var_eligible(uint32_t var_id) const;
	void finalize_entry_const_ubo_hoist_candidates();
	void emit_hoisted_const_ubo_declarations();
	bool try_capture_const_ubo_hoist(const ConstUboHoistKey &key, uint32_t result_type, uint32_t result_id,
	                                 const std::string &init_expr, std::string &out_var_name,
	                                 bool expr_is_dummy = false);
	std::unordered_set<uint32_t> batch_owned_forced_temporaries;
	static std::string strip_outer_balanced_parens(std::string s);
	static bool split_top_level_char(const std::string &s, char sep, std::vector<std::string> &out);
	static bool try_eval_const_u32_expr(const std::string &expr, uint32_t &out);
	static bool try_eval_const_u32_or_oob_expr(const std::string &expr, uint32_t &out_u32, bool &out_oob);
	static bool normalize_robust_offset(const std::string &offset_str, std::string &out_base_key,
	                                    uint64_t &out_delta, bool *out_is_wide = nullptr,
	                                    bool allow_u32_idx_add_peel = false);
	bool is_buffer_unsuitable_for_cse_or_pe(uint32_t var_id) const;
	bool is_persistent_immutable_ubo_var(uint32_t var_id) const;
	bool is_dispatch_immutable_buffer_var(uint32_t var_id) const;
	void clear_dynamic_immutable_load_cache();
	void flush_rt_call_state();
	std::vector<uint32_t> rt_mutable_load_dependees;
	bool rt_function_reads_only_immutable(uint32_t func_id, std::unordered_set<uint32_t> &visiting);
	void track_rt_mutable_load(uint32_t id, uint32_t ptr);
	void invalidate_immutable_load_cache_for_store(uint32_t dst_ptr_id);
	uint32_t find_cached_immutable_robust_load(const ImmutableRobustLoadKey &key, bool is_persistent) const;
	void record_immutable_robust_load(const ImmutableRobustLoadKey &key, uint32_t id, bool is_persistent,
	                                  uint32_t bytes);
	std::string build_batch_guard(const MSLRobustBufferBound &bound, const std::string &base_key,
	                              uint64_t max_end, bool base_key_is_wide = false);
	uint32_t try_trace_chain_root_var(uint32_t id, const std::unordered_map<uint32_t, const Instruction *> &defs) const;
	size_t try_emit_robust_load_batch(SPIRBlock &block, size_t start_idx);
	size_t try_emit_robust_store_batch(SPIRBlock &block, size_t start_idx);
	uint32_t robust_store_batch_uid = 0;
	bool buffer_var_is_restrict_non_aliased(uint32_t var_id) const;
	bool is_pure_store_batch_callee(uint32_t func_id, uint32_t depth = 0) const;
	struct Vector16BProof
	{
		bool valid = false;
		bool is_device = false;
		bool is_const = false;
		bool is_restrict = false;
		bool is_psb = false;
		StorageClass storage = StorageClassMax;
	};
	const Instruction *current_store_instruction = nullptr;
	const Instruction *current_load_instruction = nullptr;
	std::unordered_map<uint32_t, uint32_t> psb_load_alignment;
	std::unordered_set<uint32_t> psb_volatile_loads;
	std::unordered_map<uint32_t, uint32_t> func_ssa_type_ids;
	std::unordered_map<uint32_t, const Instruction *> func_ptr_load_defs;
	mutable bool aliased_binding_buffers_computed = false;
	mutable std::unordered_set<uint32_t> aliased_binding_buffer_vars;
	bool is_aliased_binding_buffer_var(uint32_t var_id) const;
	uint32_t resolve_pointer_type_id(uint32_t id) const;
	bool prove_16b_walk(uint32_t cur_id, Vector16BProof &proof, uint32_t depth,
	                    std::unordered_set<uint32_t> &visiting) const;
	bool prove_16b_aligned_pointer_chain(uint32_t ptr_id, uint32_t mem_access, uint32_t access_alignment,
	                                     Vector16BProof &out) const;
	bool prove_vec3_scalar_pair(uint32_t ptr_vec3, uint32_t ptr_scalar, uint32_t mem_access_vec3,
	                            uint32_t align_vec3, uint32_t mem_access_scalar, Vector16BProof &out_proof) const;
	std::string build_packed_vec4_ptr_expr(uint32_t ptr, bool register_expression_read,
	                                       const Vector16BProof &proof, bool for_store);
	bool build_packed_vec4_load_expr(uint32_t ptr, const SPIRType &type, bool register_expression_read,
	                                 uint32_t mem_access, uint32_t access_alignment, std::string &out_expr);
	bool try_emit_packed_vec4_load(const Instruction &instruction);
	bool try_emit_packed_vec4_store(uint32_t lhs_expression, uint32_t rhs_expression,
	                                uint32_t mem_access, uint32_t access_alignment);
	bool try_emit_unaligned_raw_psb_load(const Instruction &instruction);
	bool try_emit_unaligned_raw_psb_store(const Instruction &instruction);
	size_t try_emit_vec3_scalar_load_pair(SPIRBlock &block, size_t idx);
	size_t try_emit_vec3_scalar_store_pair(SPIRBlock &block, size_t idx);
	bool try_build_batched_vec3_scalar_load_pair(uint32_t id0, uint32_t rt0, uint32_t ptr0,
	                                             uint32_t id1, uint32_t rt1, uint32_t ptr1,
	                                             std::string &out_vec4_decl, std::string &out_v3_rhs,
	                                             std::string &out_s_rhs, uint32_t &out_v3_idx);
	bool try_emit_vec3_scalar_load_pair_ops(const Instruction &i0, const Instruction &i1,
	                                        const SPIRBlock *block_for_emit, size_t idx_start, size_t idx_end);
	bool try_emit_vec3_scalar_store_pair_ops(const Instruction &i0, const Instruction &i1,
	                                         const SPIRBlock *block_for_emit, size_t idx_start, size_t idx_end);
	uint32_t analyzed_fusion_func_id = 0;
	std::unordered_map<uint32_t, uint32_t> func_id_use_counts;
	std::unordered_set<uint32_t> func_sink_live_ids;
	std::unordered_set<uint32_t> func_sink_read_var_ids;
	std::unordered_map<uint32_t, const Instruction *> func_chain_defs;
	std::unordered_map<uint32_t, const Instruction *> func_ssa_defs;
	std::unordered_map<uint32_t, std::pair<uint32_t, size_t>> func_ssa_def_locs;
	std::unordered_map<uint32_t, SmallVector<uint32_t>> func_phi_defs;
	bool prove_non_negative_signed_index(uint32_t id, uint64_t &out_max) const override;
	bool prove_non_negative_upper_bound(uint32_t id, uint64_t &out_max, uint32_t depth = 0) const;
	struct EmittedBufferSizeHoist
	{
		uint32_t var_id;
		std::string decl_needle;
		std::string expr_name;
	};
	std::unordered_set<uint32_t> emitted_buffer_size_var_ids;
	std::unordered_set<uint32_t> used_buffer_size_var_ids;
	std::unordered_set<uint32_t> suppressed_buffer_size_var_ids;
	std::unordered_set<uint32_t> pinned_hoist_buffer_size_var_ids;
	std::unordered_set<uint32_t> inlined_buffer_size_var_ids;
	std::unordered_map<uint32_t, std::string> inlined_buffer_size_rhs_for_pass;
	SmallVector<EmittedBufferSizeHoist> emitted_buffer_size_hoists;
	bool in_buffer_size_fixup_hook = false;
	bool in_callee_arg_buffer_size = false;
	struct EmittedArgbufHoist
	{
		uint32_t var_id;
		std::string decl_needle;
		std::string ptr_name;
		bool in_loop;
	};
	SmallVector<EmittedArgbufHoist> emitted_argbuf_hoists;
	std::unordered_set<uint32_t> suppressed_argbuf_hoist_var_ids;
	struct FunctionVarAccessSummary
	{
		uint32_t store_count = 0;
		bool has_whole_load = false;
		bool has_call_arg = false;
		bool has_dynamic_chain = false;
		bool has_chain_store = false;
		bool has_volatile_access = false;
		bool has_pointer_escape = false;
		uint32_t single_store_val_id = 0;
		bool single_store_in_entry_block = false;
		size_t single_store_op_idx = SIZE_MAX;
		std::unordered_set<uint32_t> read_members;
	};
	struct SROADynArrayTarget
	{
		bool allow_store;
	};
	struct SROADynArrayChainInfo
	{
		uint32_t base_var_id = 0;
		uint32_t idx_id = 0;
		uint32_t comp_id = 0;
		bool allow_store = false;
		bool is_comp_store = false;
		std::string base_expr;
		std::string idx_expr;
		std::string comp_expr;
		std::string sub_suffix;
	};
	struct SROADynStructMemberKey
	{
		uint32_t var_id = 0;
		uint32_t member_idx = 0;
		SROADynStructMemberKey() = default;
		SROADynStructMemberKey(uint32_t v, uint32_t m)
			: var_id(v)
			, member_idx(m)
		{
		}
		bool operator==(const SROADynStructMemberKey &o) const
		{
			return var_id == o.var_id && member_idx == o.member_idx;
		}
	};
	struct SROADynStructMemberHash
	{
		size_t operator()(const SROADynStructMemberKey &k) const
		{
			return (size_t(k.var_id) * 2654435761u) ^ size_t(k.member_idx);
		}
	};
	std::unordered_map<uint32_t, FunctionVarAccessSummary> func_var_access_summary;
	std::unordered_map<uint32_t, SROADynArrayTarget> func_sroa_dyn_array_vars;
	std::unordered_map<SROADynStructMemberKey, bool, SROADynStructMemberHash> func_sroa_dyn_struct_ro_members;
	std::unordered_map<uint32_t, SROADynArrayChainInfo> func_sroa_dyn_array_chains;
	std::unordered_map<uint32_t, std::string> partial_extract_guards;
	void analyze_function_fusions(const SPIRFunction &func);
	bool sroa_vec3_array_needs_typed_zero_init(const SPIRVariable &var) const;
	std::string sroa_vec3_typed_zero_init_expression(const SPIRType &type);
	size_t try_emit_struct_copy_fusion(SPIRBlock &block, size_t idx);
	bool can_partial_extract_struct_load(const SPIRBlock &block, size_t load_idx, uint32_t load_id,
	                                     uint32_t bound_var_id) const;
	size_t try_emit_inout_copy_elision(SPIRBlock &block, size_t idx);
	size_t try_emit_readonly_array_arg_copy_elision(SPIRBlock &block, size_t idx);
	std::unordered_set<uint32_t> address_escaped_input_vars;
	void analyze_address_escaped_input_vars();
	bool robust_buffer_resolve_bound(uint32_t ptr, const SPIRType &access_type, MSLRobustBufferBound &out_bound,
	                                 uint32_t &out_bytes);
	std::string robust_buffer_predicate_for_bound(const MSLRobustBufferBound &bound, uint32_t bytes,
	                                              bool for_load = false);
	const char *resolve_volatile_addr_qual(uint32_t ptr, const SPIRType &access_type, bool is_volatile,
	                                       bool for_store = false);
	std::string narrow_lval_vec_expr(const std::string &elem_lval, const SPIRType &elem_t,
	                                 const char *addr_qual, bool is_volatile_load);
	std::string volatile_mat_col_lval_expr(const std::string &mat_lval, const SPIRType &bmat_t,
	                                       uint32_t phys_col_vecsize, uint32_t col,
	                                       const char *addr_qual, bool is_volatile_load,
	                                       bool is_packed_mat);
	uint32_t padded_struct_array_stride(const SPIRType &logical_t, uint32_t array_type_id,
	                                    const SPIRType *phys_t) const;
	bool workgroup_pointer_targets_explicit_layout_block(uint32_t id, uint32_t arr_type_id) const;
	bool backend_pointer_targets_padded_array(uint32_t base_id, uint32_t arr_type_id) const override;
	const SPIRType *peel_phys_array_type(const SPIRType *phys_t, const SPIRType &elem_t,
	                                     SPIRType &out_storage) const;
	std::string materialize_volatile_value_expr(const std::string &lval, const SPIRType &t,
	                                            const SPIRType *m_phys_t, bool m_packed, bool m_tr,
	                                            bool relaxed, uint32_t self_vecsize,
	                                            const char *addr_qual, bool is_volatile_load,
	                                            bool rhs_builtin_arr, bool lhs_builtin_arr,
	                                            uint32_t rhs_pad_stride, uint32_t lhs_pad_stride,
	                                            bool in_phys_struct, bool &vol_mat_ok,
	                                            uint32_t depth = 0, bool rhs_bool_as_short = false,
	                                            uint64_t parent_struct_mbr_key = ~uint64_t(0),
	                                            const StructArrayLayoutInfo *lhs_tail_info = nullptr,
	                                            size_t lhs_tail_dim = 0);
	void emit_volatile_store_statements(const std::string &dst_lval, const std::string &src_rval,
	                                    const SPIRType &t, const SPIRType *m_phys_t,
	                                    bool m_packed, bool m_tr,
	                                    const char *dst_addr_qual,
	                                    bool dst_builtin_arr, bool src_builtin_arr,
	                                    uint32_t dst_pad_stride, uint32_t src_pad_stride,
	                                    bool src_in_phys_struct, uint32_t depth = 0,
	                                    bool dst_bool_as_short = false);
	std::string build_robust_load_value_expr(uint32_t ptr, const SPIRType &type);
	bool can_use_branchless_const_ubo_load(uint32_t ptr, const SPIRType &type, const MSLRobustBufferBound &bound,
	                                       uint32_t access_bytes, bool is_volatile);
	std::string build_branchless_const_ubo_load_expr(uint32_t ptr, const SPIRType &type,
	                                                 const MSLRobustBufferBound &bound, uint32_t access_bytes,
	                                                 const std::string &robust_guard);
	bool is_flat_unremapped_pod_ssbo_struct(const SPIRType &type, uint32_t expected_bytes, uint32_t depth = 0) const;
	bool type_has_volatile_or_coherent_member(const SPIRType &type, uint32_t depth = 0) const;
	bool buffer_var_has_block_flag(const SPIRVariable &var, spv::Decoration flag) const;
	void mark_used_robust_zero_dev();
	bool can_use_device_robust_zero_ssbo_base(uint32_t ptr, const SPIRType &type, const MSLRobustBufferBound &bound,
	                                          uint32_t access_bytes, bool is_volatile);
	bool can_use_branchless_device_ssbo_load(uint32_t ptr, const SPIRType &type, const MSLRobustBufferBound &bound,
	                                         uint32_t access_bytes, bool is_volatile);
	bool can_use_struct_copy_fusion_walk(const SPIRType &pt, const SPIRType &lt, uint32_t depth) const;
	bool can_use_struct_copy_fusion_dev_zero(uint32_t ptr, const SPIRType &phys_type, const SPIRType &log_type,
	                                         const MSLRobustBufferBound &bound, uint32_t bytes, bool is_volatile);
	std::string build_branchless_device_ssbo_load_expr(uint32_t ptr, const SPIRType &type,
	                                                   const MSLRobustBufferBound &bound, uint32_t access_bytes,
	                                                   const std::string &robust_guard);
	bool used_robust_zero_buffer = false;
	bool ballot_vars_narrowed = false;
	void narrow_local_ballot_vars_pass();
	// False when `ptr` is not a bounded buffer access; otherwise `out` is the MSL predicate that
	// is true exactly when the access is wholly inside the descriptor's range.
	bool robust_buffer_in_bounds_expression(uint32_t ptr, uint32_t access_type_id, std::string &out,
	                                        bool for_load = false);
	bool robust_buffer_in_bounds_expression_type(uint32_t ptr, const SPIRType &access_type, std::string &out,
	                                             bool for_load = false);
	SmallVector<uint32_t> buffer_aliases_discrete;
	SmallVector<std::pair<uint32_t, uint32_t>> fbfetch_color_aliases;
	std::unordered_set<uint32_t> atomic_image_vars_emulated; // Emulate texture2D atomic operations
	std::unordered_set<uint32_t> writable_psb_types;
	std::unordered_set<uint32_t> const_device_psb_exprs;
	std::unordered_set<uint32_t> volatile_device_psb_exprs;
	std::unordered_set<uint32_t> coherent_device_psb_exprs;
	// Derived (phi/select/parameter/return/holder) StorageBuffer pointer ids that point into a Volatile/Coherent buffer.
	std::unordered_set<uint32_t> volatile_ssbo_ptr_exprs;
	std::unordered_set<uint32_t> coherent_ssbo_ptr_exprs;
	std::unordered_map<uint32_t, std::pair<uint32_t, uint32_t>> ssbo_select_branches;
	std::unordered_set<uint64_t> volatile_ssbo_struct_members;
	std::unordered_set<uint64_t> coherent_ssbo_struct_members;
	std::unordered_set<uint64_t> volatile_psb_struct_members;
	std::unordered_set<uint64_t> coherent_psb_struct_members;
	std::unordered_set<uint64_t> const_psb_struct_members;
	// Set while OpConvertPtrToU/OpBitcast take the address of a PSB lvalue only to reinterpret it as a raw integer or
	// differently typed pointer; layout (packed/RowMajor/non-canonical stride) is irrelevant then, so no escape refusal.
	bool psb_addr_only_escape = false;
	bool psb_addr_only_ready = false;
	std::unordered_set<uint32_t> psb_not_addr_only;
	bool is_psb_address_only_value(uint32_t id);
	std::unordered_set<uint32_t> pull_model_inputs;
	std::unordered_set<uint32_t> per_vertex_inputs;
	std::unordered_set<uint32_t> lazy_per_vertex_inputs;
	struct PerVertexLeafInfo
	{
		PerVertexLeafInfo() = default;
		PerVertexLeafInfo(std::string expr, uint32_t ib_t, uint32_t orig_t, uint32_t ov)
		    : ib_member_expr(std::move(expr))
		    , ib_leaf_type_id(ib_t)
		    , orig_leaf_type_id(orig_t)
		    , orig_vecsize(ov)
		{
		}
		std::string ib_member_expr;
		std::string hi_ib_member_expr;
		uint32_t ib_leaf_type_id = 0;
		uint32_t hi_ib_leaf_type_id = 0;
		uint32_t orig_leaf_type_id = 0;
		uint32_t orig_vecsize = UINT32_MAX;
	};
	struct PerVertexChainInfo
	{
		uint32_t root_var_id = 0;
		uint32_t vtx_idx_id = 0;
		uint32_t pointee_type_id = 0;
		std::vector<uint32_t> leaf_path;
		SmallVector<uint32_t> vec_comp_ids;
	};
	std::unordered_map<uint32_t, std::map<std::vector<uint32_t>, PerVertexLeafInfo>> per_vertex_leaf_members;
	std::vector<uint32_t> active_pv_path;
	std::unordered_map<uint32_t, PerVertexChainInfo> lazy_per_vertex_chains;
	std::unordered_set<uint32_t> recursive_inputs;
	uint32_t build_msl_vertex_value_type(uint32_t type_id);
	void emit_per_vertex_unflatten(const std::string &lhs_prefix, const std::string &lhs_suffix,
	                               const std::string &ib_member_expr, const SPIRType &leaf_type,
	                               uint32_t orig_vecsize = UINT32_MAX);
	bool step_per_vertex_chain_type(uint32_t &cur_type_id, const uint32_t *indices, uint32_t count,
	                                PerVertexChainInfo &info, bool stepping_from_root) const;
	bool analyze_per_vertex_input_lazy_eligibility(const SPIRVariable &var) const;
	void record_per_vertex_leaf_member(uint32_t var_id, const std::vector<uint32_t> &path,
	                                   const PerVertexLeafInfo &info);
	bool try_emit_lazy_per_vertex_access_chain(const Instruction &instruction);
	bool try_emit_lazy_per_vertex_copy_object(const Instruction &instruction);
	bool try_emit_lazy_per_vertex_load(const Instruction &instruction);

	SmallVector<SPIRVariable *> entry_point_bindings;

	// Must be ordered since array is in a specific order.
	struct DynamicBuffer
	{
		uint32_t base_index;
		uint32_t var_id;
		std::string mbr_name;
	};
	std::map<SetBindingPair, DynamicBuffer> buffers_requiring_dynamic_offset;

	// Where the sampler reduction record of a sampler or combined image sampler comes from.
	struct SamplerRecordSource
	{
		enum Kind
		{
			None,
			Constant,
			Dynamic,
			Parameter
		};
		Kind kind = None;
		uint32_t index = 0;
		uint32_t word0 = 0;
		uint32_t word1 = 0;
	};
	std::unordered_map<SetBindingPair, SamplerRecordSource, InternalHasher> sampler_record_sources;
	std::unordered_set<uint32_t> active_sampler_record_vars;
	std::unordered_map<uint32_t, std::unordered_set<uint32_t>> active_sampler_record_func_globals;
	std::unordered_set<uint32_t> active_sampler_record_params;
	std::unordered_set<uint32_t> active_sampler_record_ids;
	std::unordered_set<uint32_t> active_sampler_record_return_funcs;
	std::unordered_set<uint32_t> explicit_sampler_param_ids;
	std::unordered_map<uint32_t, uint32_t> sampler_explicit_param_types;
	std::unordered_map<uint32_t, std::pair<uint32_t, SmallVector<uint32_t>>> sampler_composite_extracts;
	std::unordered_map<uint32_t, SmallVector<uint32_t>> sampler_composite_constructs;
	std::unordered_map<uint32_t, uint32_t> sampler_copy_sources;
	std::unordered_map<uint32_t, uint32_t> sampler_copy_object_sources;
	std::unordered_map<uint32_t, std::pair<uint32_t, uint32_t>> sampler_select_operands;
	std::unordered_set<uint32_t> sampler_const_array_vars_needing_ptr;
	std::unordered_map<uint32_t, std::string> sampler_record_expr_overrides;
	std::unordered_map<uint32_t, std::string> sampler_record_var_overrides;
	std::unordered_map<uint32_t, std::string> sampler_const_array_record_names;
	std::unordered_map<uint32_t, uint32_t> active_sampler_record_var_usage_flags;
	std::vector<MSLSamplerRecordFunctionConstant> sampler_record_function_constants;
	std::unordered_map<uint32_t, size_t> var_id_to_sampler_record_fc_index;
	std::unordered_set<uint32_t> swizzle_pointer_temporaries;
	std::unordered_set<std::string> swizzle_pointer_names;
	bool uses_sampler_records() const
	{
		return msl_options.emulate_sampler_reduction || msl_options.emulate_sampler_lod_bias;
	}
	enum SamplerRecordUsageFlagBits : uint32_t
	{
		kSamplerRecordUsageReduction = 1u << 0,
		kSamplerRecordUsageLodBias   = 1u << 1,
		kSamplerRecordUsageQueryLod  = 1u << 2,
	};
	void analyze_sampler_record_usage();
	void allocate_sampler_record_function_constants();
	void finalize_sampler_record_alias_params();
	uint32_t instruction_sampler_record_usage_flags(const Instruction &i, const SPIRType &imgtype) const;
	bool instruction_uses_sampler_record(const Instruction &i, const SPIRType &imgtype) const;
	uint32_t unwrap_sampler_id(uint32_t id) const;
	uint32_t resolve_sampler_backing_id(uint32_t id);
	bool sampler_function_returns_record(const SPIRFunction &func) const;
	std::string to_sampler_record_value_expression(uint32_t id);
	SamplerRecordSource get_sampler_record_source(uint32_t id, uint32_t func_id = 0);
	bool is_dynamic_sampler_record_variable(const SPIRVariable &var);

	// Reachable image write/alias analysis and intra-BB spvImageFence coalescing.
	struct FencedImageKey
	{
		uint32_t var_id = 0;
		bool has_sb = false;
		SetBindingPair sb = {};
		std::vector<uint64_t> const_indices;

		bool operator==(const FencedImageKey &other) const
		{
			return var_id == other.var_id && has_sb == other.has_sb &&
			       (!has_sb || sb == other.sb) && const_indices == other.const_indices;
		}
	};
	struct FencedImageKeyHasher
	{
		size_t operator()(const FencedImageKey &k) const
		{
			size_t h = std::hash<uint32_t>{}(k.var_id);
			if (k.has_sb)
			{
				h ^= std::hash<uint32_t>{}(k.sb.desc_set) + 0x9e3779b9 + (h << 6) + (h >> 2);
				h ^= std::hash<uint32_t>{}(k.sb.binding) + 0x9e3779b9 + (h << 6) + (h >> 2);
			}
			for (uint64_t idx : k.const_indices)
				h ^= std::hash<uint64_t>{}(idx) + 0x9e3779b9 + (h << 6) + (h >> 2);
			return h;
		}
	};
	struct ImageConstStep
	{
		uint32_t src_id = 0;
		std::vector<uint64_t> const_indices;
		ImageConstStep() = default;
		ImageConstStep(uint32_t s, std::vector<uint64_t> idxs)
		    : src_id(s), const_indices(std::move(idxs))
		{
		}
	};
	struct ImageDynStep
	{
		uint32_t src_id = 0;
		SmallVector<uint32_t, 4> index_ssa_ids;
		ImageDynStep() = default;
		ImageDynStep(uint32_t s, SmallVector<uint32_t, 4> idxs)
		    : src_id(s), index_ssa_ids(std::move(idxs))
		{
		}
	};
	enum ImageHazardBits : uint8_t
	{
		kImgHazClean = 0x00,
		kImgHazFenceBeforeReadT = 0x01,
		kImgHazFenceBeforeWriteT = 0x02,
		kImgHazFenceBeforeReadD = 0x04,
		kImgHazFenceBeforeWriteD = 0x08,
		kImgHazDevFenceBeforeReadT = 0x10,
		kImgHazDevFenceBeforeWriteT = 0x20,
		kImgHazAllBits = 0x3F
	};
	struct ImageHazardVec
	{
		// 8 packed slots per uint64_t (8 bits/slot, bits [5:0] carry ImageHazardBits).
		SmallVector<uint64_t, 4> words;

		void reset_slots(uint32_t num_slots)
		{
			uint32_t nw = (num_slots + 7u) >> 3u;
			words.clear();
			words.resize(nw);
			for (uint32_t i = 0; i < nw; ++i)
				words[i] = 0ull;
		}
		void clear() { words.clear(); }
		bool empty() const { return words.empty(); }
		uint8_t get(uint32_t slot) const
		{
			uint32_t wi = slot >> 3u;
			if (wi >= words.size())
				return 0u;
			return static_cast<uint8_t>((words[wi] >> ((slot & 7u) * 8u)) & 0x3Fu);
		}
		void or_slot(uint32_t slot, uint8_t bits)
		{
			uint32_t wi = slot >> 3u;
			if (wi >= words.size())
				return;
			words[wi] |= (uint64_t(bits & 0x3Fu) << ((slot & 7u) * 8u));
		}
		void clear_slot_mask(uint32_t slot, uint8_t clear_bits)
		{
			uint32_t wi = slot >> 3u;
			if (wi >= words.size())
				return;
			words[wi] &= ~(uint64_t(clear_bits & 0x3Fu) << ((slot & 7u) * 8u));
		}
		void clear_all_slots_mask(uint8_t clear_bits)
		{
			uint64_t m64 = uint64_t(clear_bits & 0x3Fu) * 0x0101010101010101ull;
			for (auto &w : words)
				w &= ~m64;
		}
		bool join_from(const ImageHazardVec &other)
		{
			bool changed = false;
			size_t n = words.size() < other.words.size() ? words.size() : other.words.size();
			for (size_t i = 0; i < n; ++i)
			{
				uint64_t next = words[i] | other.words[i];
				if (next != words[i])
				{
					words[i] = next;
					changed = true;
				}
			}
			return changed;
		}
		bool intersect_from(const ImageHazardVec &other)
		{
			bool changed = false;
			size_t n = words.size() < other.words.size() ? words.size() : other.words.size();
			for (size_t i = 0; i < n; ++i)
			{
				uint64_t next = words[i] & other.words[i];
				if (next != words[i])
				{
					words[i] = next;
					changed = true;
				}
			}
			return changed;
		}
		void apply_kill_gen(const ImageHazardVec &kill, const ImageHazardVec &gen)
		{
			size_t n = words.size();
			for (size_t i = 0; i < n; ++i)
			{
				uint64_t kw = i < kill.words.size() ? kill.words[i] : 0ull;
				uint64_t gw = i < gen.words.size() ? gen.words[i] : 0ull;
				words[i] = (words[i] & ~kw) | gw;
			}
		}
	};
	struct ImageHazardSlot
	{
		enum class SlotKind : uint8_t
		{
			Unresolved = 0,
			ScalarVar,
			ArrayWildcard,
			ArrayConstElem,
			FuncParam
		};
		SlotKind kind = SlotKind::Unresolved;
		uint32_t var_id = 0;
		uint32_t func_id = 0;
		uint32_t param_index = 0;
		SmallVector<uint64_t, 4> const_indices;
		SetBindingPair sb = {};
		bool has_sb = false;
		bool is_aliased = false;
		bool is_restrict = false;
		bool is_rt_writable_storage = false;
		bool rt_format_atomic_capable = false;
		bool is_must_slot = false;
		bool has_unresolved_prov = false;
		bool has_concrete_key = false;
		uint32_t concrete_var_id = 0;
		uint32_t concrete_global_slot = ~0u;
		SmallVector<uint64_t, 4> concrete_indices;
	};
	struct FuncImageHazardSummary
	{
		ImageHazardVec must_kill;
		ImageHazardVec may_gen;
		bool has_any_return = false;
		bool is_recursive = false;
	};
	struct DynamicSSAFenceKey
	{
		uint32_t var_id = 0;
		SmallVector<uint32_t, 4> index_ssa_ids;

		bool operator==(const DynamicSSAFenceKey &other) const
		{
			if (var_id != other.var_id || index_ssa_ids.size() != other.index_ssa_ids.size())
				return false;
			for (size_t i = 0; i < index_ssa_ids.size(); ++i)
				if (index_ssa_ids[i] != other.index_ssa_ids[i])
					return false;
			return true;
		}
	};
	struct DynamicSSAFenceKeyHasher
	{
		size_t operator()(const DynamicSSAFenceKey &k) const
		{
			size_t h = std::hash<uint32_t>{}(k.var_id);
			for (uint32_t idx : k.index_ssa_ids)
				h ^= std::hash<uint32_t>{}(idx) + 0x9e3779b9 + (h << 6) + (h >> 2);
			return h;
		}
	};

	std::unordered_map<uint32_t, std::unordered_set<uint32_t>> image_provenance_defs;
	std::unordered_map<uint32_t, ImageConstStep> image_const_steps;
	std::unordered_map<uint32_t, ImageDynStep> image_dyn_steps;
	std::unordered_map<uint32_t, uint32_t> texel_ptr_to_image;
	std::unordered_map<uint32_t, uint32_t> image_copy_object_src;
	std::unordered_map<uint32_t, SmallVector<uint32_t, 4>> image_local_global_defs;
	std::unordered_map<uint32_t, SmallVector<uint32_t, 4>> image_local_param_deps;
	std::unordered_set<uint32_t> image_expr_has_unresolved;
	std::unordered_set<uint32_t> written_image_vars;
	std::unordered_set<SetBindingPair, InternalHasher> written_image_bindings;
	std::unordered_set<uint32_t> atomic_written_image_vars;
	std::unordered_set<SetBindingPair, InternalHasher> atomic_written_image_bindings;
	std::unordered_set<uint32_t> atomic_read_image_vars;
	std::unordered_set<SetBindingPair, InternalHasher> atomic_read_image_bindings;
	SmallVector<uint32_t, 8> image_var_ids;
	SmallVector<uint32_t, 8> pending_image_dependee_vars;
	struct FuncImageWriteSummary
	{
		SmallVector<uint32_t, 8> written_vars;
		SmallVector<SetBindingPair, 4> written_bindings;
		SmallVector<uint32_t, 4> written_param_indices;
		bool write_has_aliased = false;
		bool write_has_non_restrict = false;
		bool writes_unresolved = false;
	};
	std::unordered_map<uint32_t, SmallVector<uint32_t, 8>> func_read_image_vars;
	std::unordered_map<uint32_t, SmallVector<uint32_t, 4>> func_read_image_param_indices;
	std::unordered_map<uint32_t, FuncImageWriteSummary> func_image_write_summaries;
	// Input SPIR-V DecorationNonWritable image variables captured once before fixup_image_load_store_access()
	// speculatively adds NonWritable under enable_storage_image_qualifier_deduction = true.
	std::unordered_set<uint32_t> spirv_orig_nonwritable_image_vars;
	bool spirv_orig_nonwritable_captured = false;
	std::vector<ImageHazardSlot> image_hazard_slots;
	std::vector<SmallVector<uint32_t, 8>> slot_may_alias_ReadWrite;
	std::vector<SmallVector<uint32_t, 8>> slot_may_alias_WAW;
	std::unordered_map<uint32_t, uint32_t> image_scalar_var_slots;
	std::unordered_map<uint32_t, uint32_t> image_array_wildcard_slots;
	std::unordered_map<FencedImageKey, uint32_t, FencedImageKeyHasher> image_array_const_slots;
	std::unordered_map<uint64_t, uint32_t> image_func_param_slots;
	std::unordered_map<uint32_t, FuncImageHazardSummary> func_image_hazard_summaries;
	std::unordered_map<uint32_t, ImageHazardVec> block_entry_image_hazards;
	ImageHazardVec image_hazard_all_dirty_mask;
	ImageHazardVec image_hazard_barrier_dirty_mask;
	ImageHazardVec image_hazard_rt_dirty_mask;
	ImageHazardVec current_image_hazard_state;
	std::unordered_set<DynamicSSAFenceKey, DynamicSSAFenceKeyHasher> bb_fenced_ssa_clean;
	std::unordered_set<DynamicSSAFenceKey, DynamicSSAFenceKeyHasher> bb_fenced_ssa_atomic_clean;
	bool fold_next_rt_image_fence = false;
	bool any_image_written_reachable = false;
	bool any_unresolved_image_write = false;
	bool any_aliased_image_written = false;
	bool any_non_restrict_image_written = false;
	bool any_atomic_image_written = false;
	bool any_unresolved_atomic_image_write = false;
	bool any_aliased_atomic_image_written = false;
	bool any_non_restrict_atomic_image_written = false;
	bool any_atomic_image_read_reachable = false;
	bool any_unresolved_atomic_image_read = false;
	bool any_aliased_atomic_image_read = false;
	bool any_non_restrict_atomic_image_read = false;

	void analyze_image_write_and_alias_usage();
	std::unordered_set<uint32_t> selection_blocks_needing_branch_demote;
	void analyze_correlated_branch_demotion();
	std::string to_selection_condition_expression(const SPIRBlock &from_block, uint32_t cond, bool invert) override;
	uint32_t canonical_image_var_id(uint32_t var_id) const;
	uint32_t unwrap_combined_image_id(uint32_t expr_id) const;
	uint32_t unwrap_texel_ptr_image_id(uint32_t expr_id) const;
	uint32_t unwrap_copy_object_id(uint32_t expr_id) const;
	bool is_image_var_aliased(uint32_t var_id) const;
	bool is_image_var_restrict(uint32_t var_id) const;
	bool try_get_image_set_binding(uint32_t var_id, SetBindingPair &out) const;
	bool type_has_image(const SPIRType &type, uint32_t depth = 0) const;
	bool try_resolve_constant_image_key(uint32_t img_id, FencedImageKey &out_key) const;
	bool try_resolve_dynamic_ssa_key(uint32_t img_id, DynamicSSAFenceKey &out_key) const;
	bool barrier_omits_image_memory(uint32_t id_mem_sem) const;
	void resolve_image_expr_slots(uint32_t func_id, uint32_t expr_id, SmallVector<uint32_t, 4> &out_slots) const;
	void remap_callee_hazard_summary(uint32_t caller_func_id, uint32_t callee_id,
	                                 const uint32_t *call_args, uint32_t num_args,
	                                 ImageHazardVec &out_kill, ImageHazardVec &out_gen) const;
	void invalidate_bb_ssa_fences_for_slots(const SmallVector<uint32_t, 4> &target_slots,
	                                        bool clear_read_clean, bool clear_atomic_clean);
	void invalidate_bb_ssa_fences_for_mask(const ImageHazardVec &gen_mask);
	bool can_emit_image_fence(uint32_t img_id);
	bool is_image_read_only(uint32_t img_id);
	bool slot_is_read_only(uint32_t slot_idx) const;
	bool slot_may_have_atomic_write(uint32_t slot_idx) const;
	bool slot_may_have_atomic_access(uint32_t slot_idx) const;
	void query_emit_image_read_t_fence(uint32_t img_id, bool &need_fence, bool &need_dev_fence,
	                                   SmallVector<uint32_t, 4> &out_slots,
	                                   DynamicSSAFenceKey &out_dyn_key, bool &out_has_dyn_key) const;
	void apply_emit_image_read_t(const SmallVector<uint32_t, 4> &target_slots,
	                             const DynamicSSAFenceKey &dyn_key, bool has_dyn_key,
	                             bool did_fence, bool did_dev_fence);
	void query_emit_image_write_t_fence(uint32_t img_id, bool &need_fence, bool &need_dev_fence,
	                                    SmallVector<uint32_t, 4> &out_slots) const;
	void apply_emit_image_write_t(const SmallVector<uint32_t, 4> &target_slots,
	                              bool is_predicated, bool did_fence, bool did_dev_fence);
	void query_emit_image_atomic_fence(uint32_t obj, bool is_atomic_load, bool &need_fence,
	                                   SmallVector<uint32_t, 4> &out_slots,
	                                   DynamicSSAFenceKey &out_dyn_key, bool &out_has_dyn_key) const;
	void apply_emit_image_atomic(const SmallVector<uint32_t, 4> &target_slots,
	                             const DynamicSSAFenceKey &dyn_key, bool has_dyn_key,
	                             bool is_atomic_load, bool is_predicated, bool did_fence);
	void apply_emit_image_barrier(uint32_t id_mem_sem);
	void apply_emit_rt_cross_stage_dirty();
	void apply_emit_image_func_call(uint32_t callee_id, const uint32_t *call_args, uint32_t num_args);
	void add_image_dependee(uint32_t raw_vid, uint32_t expr_id, SmallVector<uint32_t, 8> &seen_vids);
	void flush_image_dependees_for_vars(const SmallVector<uint32_t, 8> &target_vars,
	                                    const SmallVector<SetBindingPair, 4> &target_bindings,
	                                    bool resolved_backing,
	                                    bool write_has_aliased,
	                                    bool write_has_non_restrict);
	void flush_image_dependees_for_expr(uint32_t img_id);
	void flush_image_dependees_for_call(uint32_t callee_id, const uint32_t *call_args, uint32_t num_args);

	bool try_get_smod_pow2_masks(uint32_t result_type_id, const SPIRType *lhs_type, uint32_t rhs_id,
	                             SmallVector<uint64_t> &out_masks) const;
	bool try_format_smod_pow2(uint32_t result_type_id, uint32_t lhs_id, uint32_t rhs_id, std::string &out_expr);
	bool try_emit_smod_pow2(uint32_t result_type, uint32_t result_id, uint32_t lhs_id, uint32_t rhs_id);

	// A sample lowered to a sampler reduction helper.
	struct SamplerReduceSite
	{
		SPVFuncImpl family = SPVFuncImplNone;
		std::string record;
		bool record_is_constant = false;
		bool has_min_lod = false;
		uint32_t component_mask = 0xFu;
		std::string allow_gather_expr = "false";
		bool eligible_for_mip0_gather = false;
	};
	SamplerReduceSite sampler_reduce_site;
	uint32_t compute_sampler_reduce_component_mask(uint32_t result_type_id, uint32_t result_id, bool is_depth) const;
	std::string resolve_sampler_reduce_allow_gather(uint32_t img_id, const SPIRType &imgtype,
	                                                const SamplerRecordSource &source);
	SamplerReduceSite get_sampler_reduce_site(const Instruction &i);
	std::string to_sampler_reduce_texture_op(const Instruction &i, bool sparse, bool *forward,
	                                         SmallVector<uint32_t> &inherited_expressions,
	                                         const SamplerReduceSite &site);

	SmallVector<uint32_t> disabled_frag_outputs;

	std::unordered_set<SetBindingPair, InternalHasher> inline_uniform_blocks;
	std::unordered_map<SetBindingPair, uint32_t, InternalHasher> inline_uniform_block_extents;
	std::unordered_map<uint32_t, uint32_t> inline_uniform_block_struct_ulongs;
	std::unordered_set<uint32_t> const_device_uniform_callee_params;
	std::unordered_set<uint32_t> const_uniform_iub_callee_params;

	// Sets whose buffers the driver binds directly, with no Vulkan descriptor
	// and so no buffer-size entry behind them. Deliberately NOT a mask over kMaxArgumentBuffers the
	// way argument_buffer_discrete_mask is: the GS->MeshEXT synthetic set is chosen as
	// (highest user set + 1) and can therefore land AT kMaxArgumentBuffers, where a mask would
	// silently drop it and restore the very bug this exempts.
	std::unordered_set<uint32_t> robust_buffer_access_exempt_sets;

	uint32_t argument_buffer_ids[kMaxArgumentBuffers];
	uint32_t argument_buffer_discrete_mask = 0;
	uint32_t argument_buffer_device_storage_mask = 0;
	uint32_t argument_buffer_sized_buffer_mask = 0;
	uint32_t argument_buffer_planes_element_major_mask = 0;
	std::unordered_set<uint32_t> argument_buffer_struct_type_ids;
	std::unordered_map<uint32_t, std::string> argbuf_var_base_name;
	static constexpr uint32_t kMixedArgbufAddrSpace = ~0u;
	std::unordered_map<uint32_t, uint32_t> sized_buffer_array_callee_param_set;
	std::unordered_map<uint32_t, const char *> tlas_array_callee_param_addr_space;
	std::unordered_map<uint32_t, uint32_t> element_major_planar_param_planes;
	std::unordered_map<uint32_t, MSLConstexprSampler> element_major_planar_param_samplers;
	std::unordered_set<uint32_t> constexpr_sampler_callee_params;
	uint32_t yuv_base_temp_counter = 0;

	bool is_sized_buffer_descriptor_set(uint32_t desc_set) const;
	bool is_sized_buffer_descriptor_var(const SPIRVariable &var) const;
	bool is_whole_array_sized_buffer_param(const SPIRFunction::Parameter &arg) const;
	bool is_sized_buffer_array_elem_expr(uint32_t id, bool &out_is_runtime) const;
	bool is_fixed_sized_buffer_array_elem_expr(uint32_t id) const;
	void propagate_sized_buffer_array_length_to_callers();
	void analyze_sized_buffer_array_callee_params();
	void analyze_tlas_array_callee_params();
	bool is_element_major_planar_set(uint32_t desc_set) const;
	bool is_element_major_planar_argbuf_var(const SPIRVariable &var, uint32_t *out_planes = nullptr) const;
	bool is_element_major_planar_param_or_var(const SPIRFunction::Parameter &arg, uint32_t *out_planes = nullptr) const;
	bool is_element_major_planar_expr(uint32_t id, uint32_t *out_planes = nullptr, bool *out_is_array = nullptr);
	void analyze_element_major_planar_callee_params();
	std::string to_element_major_plane_expr(uint32_t img_id, uint32_t plane, uint32_t plane_count,
	                                        const std::string *hoisted_base = nullptr);
	bool should_dereference(uint32_t id) override;
	std::string to_dereferenced_expression(uint32_t id, bool register_expression_read = true) override;

	void emit_argument_buffer_aliased_descriptor(const SPIRVariable &aliased_var,
	                                             const SPIRVariable &base_var);

	void analyze_argument_buffers();
	bool descriptor_set_is_argument_buffer(uint32_t desc_set) const;
	const MSLResourceBinding &get_argument_buffer_resource(uint32_t desc_set, uint32_t arg_idx) const;
	void add_argument_buffer_padding_buffer_type(SPIRType &struct_type, uint32_t &mbr_idx, uint32_t &arg_buff_index, MSLResourceBinding &rez_bind);
	void add_argument_buffer_padding_image_type(SPIRType &struct_type, uint32_t &mbr_idx, uint32_t &arg_buff_index, MSLResourceBinding &rez_bind);
	void add_argument_buffer_padding_sampler_type(SPIRType &struct_type, uint32_t &mbr_idx, uint32_t &arg_buff_index, MSLResourceBinding &rez_bind);
	void add_argument_buffer_padding_type(uint32_t mbr_type_id, SPIRType &struct_type, uint32_t &mbr_idx, uint32_t &arg_buff_index, uint32_t count);

	uint32_t get_target_components_for_fragment_location(uint32_t location) const;
	uint32_t build_extended_vector_type(uint32_t type_id, uint32_t components,
	                                    SPIRType::BaseType basetype = SPIRType::Unknown);
	uint32_t build_msl_interpolant_type(uint32_t type_id, bool is_noperspective);

	bool suppress_missing_prototypes = false;
	bool suppress_incompatible_pointer_types_discard_qualifiers = false;
	bool suppress_sometimes_unitialized = false;
	bool suppress_address_of_packed_member = false;

	void add_spv_func_and_recompile(SPVFuncImpl spv_func);

	void activate_argument_buffer_resources();

	bool type_is_msl_framebuffer_fetch(const SPIRType &type) const;
	bool var_is_msl_framebuffer_fetch(const SPIRVariable &var) const;
	bool id_is_msl_framebuffer_fetch(uint32_t id) const;
	bool is_frag_output_location_disabled(uint32_t location) const;
	void analyze_subpass_input_framebuffer_fetch();
	bool is_supported_argument_buffer_type(const SPIRType &type, const SPIRVariable *var = nullptr) const;

	enum class SubpassParamFBFetchState : uint8_t
	{
		None = 0,
		FBFetch = 1,
		Texture = 2,
		Mixed = 3
	};
	std::unordered_map<uint32_t, uint32_t> subpass_input_color_map;
	std::unordered_map<uint32_t, uint32_t> frag_output_color_map;
	std::unordered_map<uint32_t, uint32_t> subpass_input_ssa_origin;
	std::unordered_set<uint32_t> subpass_input_query_samples_vars;
	std::unordered_set<uint32_t> demoted_fbfetch_subpass_vars;
	std::unordered_set<uint32_t> subpass_explicit_param_ids;
	std::unordered_map<uint32_t, SubpassParamFBFetchState> subpass_param_fbfetch_state;
	bool need_texture_subpass_input = false;
	bool need_texture_subpass_input_ms = false;
	bool need_fbfetch_subpass_input_ms = false;
	bool has_demoted_fbfetch_subpass_input = false;

	bool variable_storage_requires_stage_io(StorageClass storage) const;

	bool needs_manual_helper_invocation_updates() const
	{
		return msl_options.manual_helper_invocation_updates && msl_options.supports_msl_version(2, 3);
	}
	bool needs_frag_discard_checks() const
	{
		return get_execution_model() == ExecutionModelFragment && msl_options.supports_msl_version(2, 3) &&
		       msl_options.check_discarded_frag_stores && frag_shader_needs_discard_checks;
	}

	bool has_additional_fixed_sample_mask() const { return msl_options.additional_fixed_sample_mask != 0xffffffff; }
	std::string additional_fixed_sample_mask_str() const;

	// OpcodeHandler that handles several MSL preprocessing operations.
	struct OpCodePreprocessor : OpcodeHandler
	{
		explicit OpCodePreprocessor(CompilerMSL &compiler_)
		    : OpcodeHandler(compiler_), self(compiler_)
		{
			enable_result_types = true;
			// The 64-bit min/max usage scan costs an insert per operand of
			// every instruction — only pay it for modules that can contain the ops.
			for (spv::Capability cap : compiler_.get_declared_capabilities())
				if (cap == spv::CapabilityInt64Atomics)
					scan_atomic64_usage = true;
		}

		bool handle(Op opcode, const uint32_t *args, uint32_t length) override;
		CompilerMSL::SPVFuncImpl get_spv_func_impl(Op opcode, const uint32_t *args, uint32_t length);
		void check_resource_write(uint32_t var_id);

		CompilerMSL &self;
		std::unordered_map<uint32_t, uint32_t> image_pointers_emulated; // Emulate texture2D atomic operations
		// 64-bit min/max usage scan (feeds CompilerMSL::atomic64_result_unused).
		// candidates = result ids of 64-bit OpAtomicUMin/UMax; seen_arg_ids = every id any
		// instruction consumes (result/type slots excluded at the defs), so candidates
		// absent from it have provably unused results. SSA id uniqueness makes the blanket
		// scan safe; forward references (OpPhi) are covered because the sets are only
		// compared after the whole traversal.
		std::unordered_set<uint32_t> atomic64_minmax_candidates;
		std::unordered_set<uint32_t> seen_arg_ids;
		bool scan_atomic64_usage = false;
		bool suppress_missing_prototypes = false;
		bool uses_atomics = false;
		bool uses_image_write = false;
		bool uses_buffer_write = false;
		bool uses_discard = false;
		bool needs_local_invocation_index = false;
		bool needs_subgroup_invocation_id = false;
		bool needs_subgroup_size = false;
		bool needs_sample_id = false;
		bool needs_helper_invocation = false;
		bool uses_cooperative_matrix = false;
	};

	// Instruction-level audit for Options::demote_fp64_to_fp32. Rejects the
	// bit-pattern observers of a 64-bit float value (OpBitcast, Pack/UnpackDouble2x32):
	// after demotion those would read a numerically meaningless 32-bit representation.
	// double_value_ids tracks double-typed result ids so a bitcast FROM a double is
	// caught as well as one TO a double (defs precede uses in the traversal). Type-,
	// variable- and constant-level shapes are audited in demote_fp64_to_fp32_pass().
	// Known gap, safe by construction: a double FUNCTION PARAMETER in a callee has no
	// def instruction, so a bitcast of it escapes this audit — but the demoted emission
	// then hits as_type<> with mismatched sizes and fails loudly at the Metal frontend;
	// silent corruption is impossible either way.
	struct Fp64DemotionAudit : OpcodeHandler
	{
		explicit Fp64DemotionAudit(CompilerMSL &compiler_)
		    : OpcodeHandler(compiler_), self(compiler_)
		{
		}

		bool handle(Op opcode, const uint32_t *args, uint32_t length) override;

		CompilerMSL &self;
		std::unordered_set<uint32_t> double_value_ids;
	};

	// OpcodeHandler that scans for uses of sampled images
	struct SampledImageScanner : OpcodeHandler
	{
		explicit SampledImageScanner(CompilerMSL &compiler_)
		    : OpcodeHandler(compiler_), self(compiler_)
		{
		}

		CompilerMSL &self;
		bool handle(Op opcode, const uint32_t *args, uint32_t) override;
	};

	// Sorts the members of a SPIRType and associated Meta info based on a settable sorting
	// aspect, which defines which aspect of the struct members will be used to sort them.
	// Regardless of the sorting aspect, built-in members always appear at the end of the struct.
	struct MemberSorter
	{
		enum SortAspect
		{
			LocationThenBuiltInType,
			Offset
		};

		void sort();
		bool operator()(uint32_t mbr_idx1, uint32_t mbr_idx2);
		MemberSorter(SPIRType &t, Meta &m, SortAspect sa);

		SPIRType &type;
		Meta &meta;
		SortAspect sort_aspect;
	};
};
} // namespace SPIRV_CROSS_NAMESPACE

#endif
