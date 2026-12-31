#version 460 core
#define STAGE_FRAGMENT 1
#include "bindings.glsl"
#define PBR_DUST
#pragma param(dust, 2, 3, 1, zero)
#include "mat_pbr.glsl"
