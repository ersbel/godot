/**************************************************************************/
/*  working_color_space.h                                                 */
/**************************************************************************/
/* WOOZOO: working colour space for 3D rendering (like Unreal's "Working  */
/* Color Space"). Project setting rendering/color/working_color_space:    */
/*   0 = linear sRGB / Rec. 709 primaries (Godot default)                 */
/*   1 = ACEScg (AP1 primaries)                                           */
/* With ACEScg every colour entering 3D lighting (material albedo /       */
/* emission / backlight, light colours, ambient, fog, sky, background) is */
/* converted Rec. 709 -> AP1, lighting and post effects run in AP1, and   */
/* tonemapping converts AP1 -> Rec. 709 before the tonemap curve.         */
/* 2D canvas rendering is untouched. Restart required (shader defines).   */
/**************************************************************************/

#pragma once

#include "core/config/project_settings.h"
#include "core/math/color.h"
#include "core/string/ustring.h"

inline bool rd_working_space_acescg() {
	static const bool acescg = int(GLOBAL_GET("rendering/color/working_color_space")) == 1;
	return acescg;
}

// Shader define for scene / sky / tonemap shaders.
inline String rd_working_space_defines() {
	return rd_working_space_acescg() ? String("\n#define WORKING_SPACE_ACESCG\n") : String();
}

// Linear Rec. 709 colour -> working space (Bradford D65 -> D60, same matrix as the shaders).
inline Color rd_to_working_space(const Color &p_linear) {
	if (!rd_working_space_acescg()) {
		return p_linear;
	}
	return Color(
			0.6131324224f * p_linear.r + 0.3395380158f * p_linear.g + 0.0474166960f * p_linear.b,
			0.0701243808f * p_linear.r + 0.9163940113f * p_linear.g + 0.0134515240f * p_linear.b,
			0.0205876575f * p_linear.r + 0.1095745716f * p_linear.g + 0.8697854040f * p_linear.b,
			p_linear.a);
}
