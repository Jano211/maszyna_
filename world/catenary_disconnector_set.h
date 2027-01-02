/*
This Source Code Form is subject to the
terms of the Mozilla Public License, v.
2.0. If a copy of the MPL was not
distributed with this file, You can
obtain one at
http://mozilla.org/MPL/2.0/.
*/
#pragma once

#include "world/catenary_cantilever.h"

#include <array>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

// supports and drive of a disconnector on a mast (cards 23-0541/0542, 83-0661...0677): the bracket 4750 under the disconnector, the guide
// 4770 of its rod, the box of the drive on two supports 4790 / 4780. What holds them follows the mast: hook bolts for its channel section,
// clamps on its flanges by its thickness, or rods round it with an angle at the back

namespace catenary {

// a part: X away from the axis of the mast, Y along the face it stands on, Z over the rail head
struct disconnector_piece {
    std::string part;
    std::string skin;                   // without the word of the wear; empty - of the fittings
    std::array<double, 3> at { 0.0, 0.0, 0.0 };
    bool lever { false };               // +X of the model along the face, raised by angle; otherwise away from the mast
    double angle { 0.0 };               // [degrees]
};

struct disconnector_set {
    std::vector<disconnector_piece> pieces;
    double seat { 0.0 };                // the middle of the base of the disconnector from the axis of the mast
    std::array<double, 3> rod { 0.0, 0.0, 0.0 };    // where the rod goes into the drive
};

struct disconnector_site {
    cantilever_pole const &pole;
    bool parallel { false };            // along the track, on the face behind the mast; otherwise on its side
    bool motor { false };
    double height { 0.0 };              // of the base of the disconnector over the rail head
    double drive_height { 0.0 };        // of the place where the rod goes into the drive
    std::string_view drive {};          // box chosen in the entry; empty - the usual one
    disconnector_unit const *unit { nullptr };  // the disconnector, for supports of its own; nullptr - the usual ones
    bool other_side { false };          // on the other side of the mast than usual
    double shown { 0.0 };               // 0 - closed ... 1 - the full turn
};

// a mast of a gantry as the pole its supports hold on, turned by 90 degrees about its axis: the two channels stand one from the other along
// the track, so "parallel" of disconnector_site is the other way round for it
cantilever_pole pole_of_mast( gantry_mast const &Mast );

// nullopt - the catalogue or the mast has no supports for a disconnector
std::optional<disconnector_set> assemble_disconnector( cantilever_catalog const &Catalog, disconnector_site const &Site );

// where the moving parts of a disconnector are, in the axes of its base (X along the blade, Z up)
struct disconnector_pose {
    std::array<double, 2> blade { 0.0, 0.0 };   // zero of the blade
    double turn { 0.0 };                        // of the blade, from +X towards +Z, rad
    std::array<double, 2> joint { 0.0, 0.0 };   // of the insulator with the blade, or its bearing in the base
    double lean { 0.0 };                        // of an insulator in a bearing, towards +X, rad
};
// Shown: 0 - closed, 1 - at the end of the movement
disconnector_pose pose_disconnector( disconnector_unit const &Unit, double Shown );
// where the cord "from" is fixed in that position, in the axes of the base: its terminal may move with the cradle
std::array<double, 3> disconnector_wire_in( disconnector_unit const &Unit, disconnector_pose const &Pose );

// the unit of a set: the one chosen, when the catalogue has it and it has an earthing contact just as the card, otherwise the usual one of the card
disconnector_unit const *unit_of_disconnector( cantilever_catalog const &Catalog, std::string_view Chosen, bool Earthing );

} // namespace catenary
