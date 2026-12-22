#pragma once
#include <string>
struct mock_globals { bool CatenaryProcedural { true }; bool bLoadTraction { true }; std::string asCurrentSceneryPath; float ZoomFactor { 1.f }; float fDistanceFactor { 1.f }; float AirTemperature { 15.f }; bool world_source { false }; bool world_binary_standalone { false }; bool gfx_catenary_far_supports { false }; };
extern mock_globals Global;
