/*
This Source Code Form is subject to the
terms of the Mozilla Public License, v.
2.0. If a copy of the MPL was not
distributed with this file, You can
obtain one at
http://mozilla.org/MPL/2.0/.
*/

// the mesh of a rail drawn from afar: what of its strip can't be told there is left out

#pragma once

#include <cstddef>

#include "rendering/geometrybank.h"

namespace track_rails
{

// how far the surface of a rail may move as it's made simpler [m]. from 150 m, where the far rails begin, a pixel of a view 1440 lines
// high is over 8 cm
double constexpr farRailTolerance{0.01};

// the strip of a rail lofted along its path (TSegment::RenderLoft()), pairs of points for each of the Ring points of its profile, with
// fewer sections along the path and fewer points of the profile. its top sinks by no more than 2 mm, and the ends stay where they
// are. a strip of another layout comes back as it was
gfx::vertex_array FarRail(gfx::vertex_array const &Strip, std::size_t Ring, double Tolerance = farRailTolerance);

} // namespace track_rails
