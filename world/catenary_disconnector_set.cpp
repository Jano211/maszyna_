/*
This Source Code Form is subject to the
terms of the Mozilla Public License, v.
2.0. If a copy of the MPL was not
distributed with this file, You can
obtain one at
http://mozilla.org/MPL/2.0/.
*/
#include "stdafx.h"
#include "world/catenary_disconnector_set.h"

#include <algorithm>
#include <cmath>
#include <memory>
#include <numbers>
#include <numeric>
#include <utility>

namespace {

// clear distance of a screw from what it goes past
double constexpr kScrewGap { 0.012 };
// a rod sticks out of its nut at least this much (the angle 6 mm, the nut 13 mm)
double constexpr kRodEnd { 0.022 };
double constexpr kAngleThickness { 0.006 };
// a support with its own hook bolts still fits a mast which differs by this much, in the channel and in the depth; one whose parts behind
// the mast are a model of their own goes further
double constexpr kChannelSlack { 0.011 };
double constexpr kDepthSlack { 0.035 };
double constexpr kDepthSlackTwoParts { 0.065 };

// flange of a channel section by its height: C120 55 mm ... C200 75 mm
double
flange( double const Channel ) {
    return 0.025 + 0.25 * Channel;
}

// the drive Name; without it (or with an unknown one) the first of the kind; nullptr - none
catenary::disconnector_drive const *
drive_named( std::vector<catenary::disconnector_drive> const &Drives, std::string_view const Name, bool const Motor ) {
    auto found { std::ranges::find( Drives, Name, &catenary::disconnector_drive::name ) };
    if( found == Drives.end() ) { found = std::ranges::find( Drives, Motor, &catenary::disconnector_drive::motor ); }
    return found != Drives.end() ? std::to_address( found ) : nullptr;
}

bool
fits( catenary::disconnector_mounting const &Support, catenary::cantilever_pole const &Pole, double const Height ) {
    if( Support.channel <= 0.0 ) { return true; }
    auto const slack { Support.back.empty() ? kDepthSlack : kDepthSlackTwoParts };
    return Pole.disconnector == "hooks" && std::abs( Pole.width - Support.channel ) <= kChannelSlack
        && ( Support.thick <= 0.0 || std::abs( Pole.depth( Height ) - Support.thick ) <= slack );
}

// the support Name made for the mast at Height; without one (or without a name) Usual
catenary::disconnector_mounting const *
support_named( catenary::cantilever_catalog const &Catalog, std::string_view const Name, catenary::cantilever_pole const &Pole, double const Height, catenary::disconnector_mounting const *Usual ) {
    if( Name.empty() ) { return Usual; }
    auto const &all { Catalog.disconnector_mountings() };
    auto const found { std::ranges::find_if( all, [ Name, &Pole, Height ]( catenary::disconnector_mounting const &Support ) { return Support.name == Name && fits( Support, Pole, Height ); } ) };
    return found != all.end() ? std::to_address( found ) : Usual;
}

struct set_builder {
    catenary::disconnector_site const &site;
    catenary::disconnector_mounting const &screws;
    catenary::disconnector_set set {};

    // half of the mast from its axis to the face the set stands on, and along that face
    double out( double const Height ) const { return 0.5 * ( site.parallel ? site.pole.depth( Height ) : width( Height ) ); }
    double along( double const Height ) const { return 0.5 * ( site.parallel ? width( Height ) : site.pole.depth( Height ) ); }
    // an I-beam has no width of its own in the catalogue: a square
    double width( double const Height ) const { return site.pole.width > 0.0 ? site.pole.width : site.pole.depth( Height ); }

    void put( std::string const &Part, double const X, double const Y, double const Z ) {
        if( false == Part.empty() ) { set.pieces.push_back( { Part, screws.skin, { X, Y, Z } } ); }
    }
    void put_rods( double const Face, double const Side, double const Height ) {
        auto const thick { 2.0 * Face };
        auto const found { std::ranges::find_if( screws.rods, [ thick ]( std::pair<double, std::string> const &Rod ) { return Rod.first >= thick + kRodEnd; } ) };
        if( found == screws.rods.end() ) { return; }
        for( auto const side : { -Side - kScrewGap, Side + kScrewGap } ) {
            put( found->second, Face, side, Height );
            put( screws.nut, -Face - kAngleThickness, side, Height );
        }
    }
    void put_hooks( double const Face, double const Height ) {
        auto const channel { site.pole.width };
        auto const found { std::ranges::min_element( screws.hooks, {}, [ channel ]( std::pair<double, std::string> const &Hooks ) { return std::abs( Hooks.first - channel ); } ) };
        if( found != screws.hooks.end() ) { put( found->second, Face, 0.0, Height ); }
    }
    void put_clamps( double const Face, double const Side, double const Height ) {
        auto const place { Side - flange( site.pole.width ) - kScrewGap };
        put( screws.clamp, Face, -place, Height );
        put( screws.clamp, Face, place, Height );
    }
    void put_support( catenary::disconnector_mounting const &Support, double const Height ) {
        auto const face { out( Height ) };
        auto const side { along( Height ) };
        auto const rods { site.pole.disconnector == "rods" };
        auto const &front { site.other_side || Support.mirror.empty() ? Support.front : Support.mirror };
        auto const &back { site.other_side || Support.mirror_back.empty() ? Support.back : Support.mirror_back };
        set.pieces.push_back( { front, Support.skin, { face, Support.shift, Height } } );
        auto const own { Support.channel > 0.0 };
        if( ( rods || own ) && false == Support.back.empty() ) { set.pieces.push_back( { back, Support.skin, { -face, 0.0, Height } } ); }
        if( own ) { return; }
        for( auto const row : Support.rows ) {
            if( rods ) { put_rods( face, side, Height + row ); }
            else if( site.parallel ) { put_hooks( face, Height + row ); }
            else { put_clamps( face, side, Height + row ); }
        }
    }
    void put_drive( catenary::disconnector_drive const &Drive, catenary::disconnector_mounting const &Support ) {
        auto const bottom { site.drive_height - Drive.rod[ 2 ] };
        // the box hangs plumb on the support which reaches out the most
        auto back { 0.0 };
        for( auto const foot : Drive.feet ) {
            put_support( Support, bottom + foot );
            back = std::max( back, out( bottom + foot ) + Support.seat[ 0 ] );
        }
        if( Drive.feet.empty() ) { back = out( bottom ) + Support.seat[ 0 ]; }
        set.pieces.push_back( { Drive.body, Drive.skin, { back, 0.0, bottom } } );
        if( false == Drive.lever.empty() ) {
            set.pieces.push_back( { Drive.lever, Drive.skin, { back + Drive.pivot[ 0 ], Drive.pivot[ 1 ], bottom + Drive.pivot[ 2 ] }, true,
                std::lerp( Drive.angles[ 0 ], Drive.angles[ 1 ], std::clamp( site.shown, 0.0, 1.0 ) ) } );
        }
        set.rod = { back + Drive.rod[ 0 ], Drive.rod[ 1 ], site.drive_height };
    }
};

} // namespace

namespace catenary {

cantilever_pole
pole_of_mast( gantry_mast const &Mast ) {
    cantilever_pole pole;
    pole.name = Mast.name;
    pole.top = Mast.height;
    pole.length = Mast.height;
    pole.width = Mast.length;
    pole.depth_top = Mast.width;
    pole.depth_base = Mast.width;
    pole.disconnector = Mast.disconnector;
    return pole;
}

std::optional<disconnector_set>
assemble_disconnector( cantilever_catalog const &Catalog, disconnector_site const &Site ) {
    auto const *bracket { Catalog.disconnector_mounting( "bracket" ) };
    auto const *guide { Catalog.disconnector_mounting( "guide" ) };
    auto const *screws { Catalog.disconnector_mounting( "screws" ) };
    auto const *drive { drive_named( Catalog.disconnector_drives(), Site.drive, Site.motor ) };
    if( Site.pole.disconnector.empty() || bracket == nullptr || screws == nullptr || drive == nullptr ) { return std::nullopt; }
    auto const *support { Catalog.disconnector_mounting( drive->motor ? "motor" : "hand" ) };
    if( support == nullptr ) { return std::nullopt; }
    set_builder builder { Site, *screws };
    std::size_t const side { Site.parallel ? 0U : 1U };
    if( Site.unit != nullptr ) {
        bracket = support_named( Catalog, Site.unit->brackets[ side ], Site.pole, Site.height, bracket );
        auto const &name { Site.unit->guides[ side ] };
        guide = name == "none" ? nullptr : support_named( Catalog, name, Site.pole, std::midpoint( Site.height, Site.drive_height ), guide );
    }
    support = support_named( Catalog, drive->supports[ side ], Site.pole, Site.drive_height, support );
    auto const height { Site.height - bracket->seat[ 1 ] };
    builder.put_support( *bracket, height );
    builder.set.seat = builder.out( height ) + bracket->seat[ 0 ];
    if( guide != nullptr ) { builder.put_support( *guide, std::midpoint( height, Site.drive_height ) ); }
    builder.put_drive( *drive, *support );
    return std::move( builder.set );
}

disconnector_pose
pose_disconnector( disconnector_unit const &Unit, double const Shown ) {
    if( Unit.leaning ) {
        return { .blade = { Unit.swing[ 0 ] + Unit.slide * Shown, Unit.swing[ 2 ] }, .joint = { Unit.push[ 0 ], Unit.push[ 2 ] },
            .lean = std::lerp( Unit.lean[ 0 ], Unit.lean[ 1 ], Shown ) * std::numbers::pi / 180.0 };
    }
    auto const angle_of = []( std::array<double, 3> const &Point ) { return std::atan2( Point[ 2 ], Point[ 0 ] ); };
    auto const full { angle_of( Unit.push_end ) - angle_of( Unit.push ) };
    auto const turn { full * Shown };
    auto const c { std::cos( turn ) };
    auto const s { std::sin( turn ) };
    return { .blade = { Unit.swing[ 0 ], Unit.swing[ 2 ] }, .turn = turn,
        .joint = { Unit.swing[ 0 ] + Unit.push[ 0 ] * c - Unit.push[ 2 ] * s, Unit.swing[ 2 ] + Unit.push[ 0 ] * s + Unit.push[ 2 ] * c } };
}

std::array<double, 3>
disconnector_wire_in( disconnector_unit const &Unit, disconnector_pose const &Pose ) {
    if( false == Unit.wire_in_moves ) { return Unit.wire_in; }
    auto const x { Unit.wire_in[ 0 ] - Unit.swing[ 0 ] };
    auto const z { Unit.wire_in[ 2 ] - Unit.swing[ 2 ] };
    auto const c { std::cos( Pose.turn ) };
    auto const s { std::sin( Pose.turn ) };
    return { Pose.blade[ 0 ] + x * c - z * s, Unit.wire_in[ 1 ], Pose.blade[ 1 ] + x * s + z * c };
}

disconnector_unit const *
unit_of_disconnector( cantilever_catalog const &Catalog, std::string_view const Chosen, bool const Earthing ) {
    if( auto const *chosen { Chosen.empty() ? nullptr : Catalog.disconnector_unit( Chosen ) }; chosen != nullptr && chosen->ground == Earthing ) { return chosen; }
    return Catalog.disconnector_unit( Earthing ? "7430" : "7420" );
}

} // namespace catenary
