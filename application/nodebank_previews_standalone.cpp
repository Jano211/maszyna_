#include "stdafx.h"

#include "application/offscreen_standalone.h"
#include "model/AnimModel.h"
#include "rendering/renderer.h"
#include "scene/scenenode.h"
#include "utilities/globalsession.h"
#include "utilities/Logs.h"
#include "utilities/parser.h"
#include "utilities/utilities.h"
#include "world/catenary_cantilever.h"
#include "editor/editorPreviews.hpp"
#include <png.h>
#include <cstring>
#include <cmath>
#include <fstream>
#include <map>
#include <numbers>
#include <set>
#include <span>
#include <sstream>
#include <format>

// standalone generation of preview images of the models of the node bank of the scenery editor:
// -generate-nodebank-previews [-entries "node ... endmodel" ...] [-catenary] [-resolution <pixels>] [-margin <pixels>] [-no-shadows] [-software]
// -catenary: the models of the catenary catalogue (data/traction_supports.txt) and the cantilevers put together by their cards
// (data/traction_cantilevers.txt) instead of the node bank, for the catenary editor
// each image is a square png on white background, saved in textures/previews/nodebank under the path of the model

namespace
{

struct preview_settings
{
	std::vector<std::string> entries; // node definitions to draw. the whole node bank if empty
	int resolution{1024};
	int margin{64};
	bool shadows{true};
	bool software{false};
	bool catenary{false}; // the masts, beams, drops and poles of the catenary catalogue (data/traction_supports.txt)
};

bool parse_arguments(int const Argc, char *Argv[], preview_settings &Settings)
{
	int i{2};
	while (i < Argc)
	{
		if (std::string const token{Argv[i]}; token == "-entries")
		{
			while ((i + 1 < Argc) && (Argv[i + 1][0] != '-'))
			{
				Settings.entries.emplace_back(Argv[++i]);
			}
		}
		else if (token == "-resolution")
		{
			if ((i + 1 >= Argc) || (false == offscreen::ParseNumber(Argv[i + 1], Settings.resolution)) || (Settings.resolution < 16))
			{
				offscreen::Report("-resolution needs a number of pixels, 16 or more", true);
				return false;
			}
			++i;
		}
		else if (token == "-margin")
		{
			if ((i + 1 >= Argc) || (false == offscreen::ParseNumber(Argv[i + 1], Settings.margin)) || (Settings.margin < 0))
			{
				offscreen::Report("-margin needs a number of pixels, 0 or more", true);
				return false;
			}
			++i;
		}
		else if (token == "-no-shadows")
		{
			Settings.shadows = false;
		}
		else if (token == "-software")
		{
			Settings.software = true;
		}
		else if (token == "-catenary")
		{
			Settings.catenary = true;
		}
		else
		{
			offscreen::Report("unknown option " + token, true);
			return false;
		}
		++i;
	}
	if (Settings.margin * 2 >= Settings.resolution)
	{
		offscreen::Report("the margin leaves no room for the model at this resolution", true);
		return false;
	}
	return true;
}

// a pole, a mast or a beam of the catenary catalogue
struct SupportModel
{
	std::string kind;
	std::string model;
	std::string skin; // of its own, for a mast or a drop with one
	bool drop{false};
	bool single{false};
	double span{0.0};
};

// "skins <path with *> <words after commas>" of a mast: the first of the textures, the default one
void readSkins(std::istringstream &Words, SupportModel &Support)
{
	std::string path;
	std::string names;
	Words >> path >> names;
	if (auto const star{path.find('*')}; star != std::string::npos)
		Support.skin = path.replace(star, 1, names.substr(0, names.find(',')));
}

// reads a line of the catalogue; false for one of another kind or without a model
bool readSupport(std::string &Line, SupportModel &Support)
{
	if (auto const comment{Line.find("//")}; comment != std::string::npos)
		Line.erase(comment);
	std::istringstream words{Line};
	std::string name;
	std::string token;
	words >> Support.kind >> name;
	if (Support.kind != "pole" && Support.kind != "mast" && Support.kind != "beam")
		return false;
	while (words >> token)
	{
		if (token == "model")
			words >> Support.model;
		else if (token == "drop")
			Support.drop = true;
		else if (token == "skin")
			words >> Support.skin;
		else if (token == "skins")
			readSkins(words, Support);
		else if (token == "single")
			Support.single = true;
		else if (token == "span")
			words >> Support.span;
	}
	return false == Support.model.empty();
}

// the kind of a beam: the folder of its model
std::string beamKind(SupportModel const &Beam)
{
	auto const slash{Beam.model.rfind('/')};
	return slash == std::string::npos ? std::string{} : Beam.model.substr(0, slash);
}

// the beams go every 0.1 m: one image for each full metre of a kind (the folder of the model), the beam
// nearest to that metre; the editor shows it for all beams around it (editormodecatenary.cpp, catenary_preview)
void addBeams(std::vector<SupportModel> const &Beams, std::set<std::string, std::less<>> &Models, std::vector<std::string> &Entries)
{
	std::set<long> metres;
	for (auto const &item : Beams)
		metres.insert(std::lround(item.span));
	for (auto const metre : metres)
	{
		auto const *best{&Beams.front()};
		for (auto const &item : Beams)
			if (std::abs(item.span - static_cast<double>(metre)) < std::abs(best->span - static_cast<double>(metre)))
				best = &item;
		if (Models.emplace(best->model + "|beam").second)
			Entries.emplace_back("node -1 0 none model 0 0 0 0 " + best->model + ".t3d siec_trakcyjna/bramki_new1 endmodel");
	}
}

// the models of the catenary catalogue (data/traction_supports.txt) as node definitions, for the thumbnails of the catenary editor:
// "pole|mast|beam <name> model <path> ...". The single elements of beams (of the semi-gantries, 30xx) have an image each.
// Those with no texture of their own get that of their model, the masts, beams and drops (poles with "drop") of the gantries the first gantry texture of the editor, which looks them up by the same skin
// (editormodecatenary.cpp)
std::vector<std::string> catenary_entries()
{
	std::vector<std::string> entries;
	catenary::cantilever_catalog catalog;
	std::vector<std::string> errors;
	catalog.load("data/traction_supports.txt", errors);
	for (auto const &[name, beam] : catalog.beams())
	{
		if (false == beam.single || beam.model.empty())
			continue;
		auto const skin{catalog.beam_skin(beam)};
		entries.emplace_back("node -1 0 none model 0 0 0 0 " + beam.model + ".t3d " + (skin.empty() ? "siec_trakcyjna/bramki_new1" : skin) + " endmodel");
	}
	std::ifstream file("data/traction_supports.txt", std::ios_base::in | std::ios_base::binary);
	std::set<std::string, std::less<>> models;
	std::map<std::string, std::vector<SupportModel>, std::less<>> beams;
	std::string line;
	while (std::getline(file, line))
	{
		SupportModel support;
		if (false == readSupport(line, support))
			continue;
		if (support.kind == "beam")
		{
			if (false == support.single)
				beams[beamKind(support)].push_back(support);
			continue;
		}
		auto const gantry{support.kind != "pole" || support.drop};
		auto skin{gantry ? std::string{"siec_trakcyjna/bramki_new1"} : std::string{"none"}};
		if (false == support.skin.empty())
			skin = support.skin;
		if (models.emplace(support.model + "|" + skin).second)
			entries.emplace_back("node -1 0 none model 0 0 0 0 " + support.model + ".t3d " + skin + " endmodel");
	}
	for (auto const &[kind, items] : beams)
		addBeams(items, models, entries);
	return entries;
}

// node definitions of the node bank, read the way the node bank panel of the editor reads them
std::vector<std::string> nodebank_entries()
{
	std::vector<std::string> entries;
	std::ifstream file("nodebank.txt", std::ios_base::in | std::ios_base::binary);
	std::string line;
	while (std::getline(file, line))
	{
		if (line.size() < 4)
		{
			continue;
		}
		auto const nodestart{line.find("node")};
		if (nodestart == std::string::npos)
		{
			// group header
			continue;
		}
		auto entry{line.substr(nodestart)};
		while ((false == entry.empty()) && ((entry.back() == '\r') || (entry.back() == '\n')))
		{
			entry.pop_back();
		}
		entries.emplace_back(entry);
	}
	return entries;
}

bool save_png(std::string const &Path, std::vector<std::uint8_t> const &Image, int const Size)
{
	std::error_code error;
	std::filesystem::create_directories(std::filesystem::path(Path).parent_path(), error);
	png_image png;
	std::memset(&png, 0, sizeof(png_image));
	png.version = PNG_IMAGE_VERSION;
	png.width = Size;
	png.height = Size;
	png.format = PNG_FORMAT_RGB;
	return (png_image_write_to_file(&png, Path.c_str(), 0, Image.data(), Size * 3, nullptr) != 0);
}

// draws the preview in the seasons in turn, for a model shown only in some of them (winter_variant and the like), which draws
// nothing out of season. only the variants change: the textures of a .mat with seasonal blocks were picked when the model
// loaded, in summer, so a winter variant with such a material is drawn with its summer textures. returns: true when one of them
// drew it
bool render_in_a_season(TAnimModel *Instance, preview_settings const &Settings, std::vector<std::uint8_t> &Image)
{
	std::array<char const *, 4> const seasons{"summer:", "winter:", "spring:", "autumn:"};
	auto const season{Global.Season};
	auto const drawn{std::ranges::any_of(seasons, [&](char const *Season) {
		if (season == Season)
		{
			return false; // drawn in it already
		}
		Global.Season = Season;
		Instance->on_season_update();
		return GfxRenderer->Render_Preview(std::span{&Instance, 1}, Settings.resolution, Settings.margin, Settings.shadows, Image);
	})};
	Global.Season = season;
	Instance->on_season_update();
	return drawn;
}

// the instance of a node definition, turned as it says and put at Location; nullptr with the reason in Outcome when there's none
TAnimModel *load_instance(std::string const &Entry, glm::dvec3 const &Location, std::string &Outcome)
{
	cParser parser(Entry, cParser::buffer_TEXT);
	parser.getTokens(); // node
	scene::node_data nodedata;
	parser.getTokens(4);
	parser >> nodedata.range_max >> nodedata.range_min >> nodedata.name >> nodedata.type;
	if (nodedata.name == "none")
	{
		nodedata.name.clear();
	}
	if (nodedata.type != "model")
	{
		Outcome = "skipped, node of type " + nodedata.type + " isn't a model";
		return nullptr;
	}
	// placement in the scenery is of no use here, the rotation however is a part of the look of the node
	glm::dvec3 location;
	glm::vec3 rotation{0.f};
	parser.getTokens(4);
	parser >> location.x >> location.y >> location.z >> rotation.y;
	// NOTE: instances are kept, as the rest of the simulator assumes scenery nodes live until the exit
	auto *instance = new TAnimModel(nodedata);
	instance->Angles(rotation);
	instance->Load(&parser, false);
	if (instance->pModel == nullptr)
	{
		Outcome = "model not found";
		return nullptr;
	}
	instance->location(Location);
	return instance;
}

// the node definition of a part of a cantilever
std::string cantilever_entry(catenary::cantilever_catalog const &Catalog, catenary::cantilever_placement const &Placement, catenary::cantilever_scene_part const &Part)
{
	auto const model{Placement.model.empty() ? Catalog.models() + Placement.part : Placement.model};
	return std::format("node -1 0 none model 0 0 0 0 {}.t3d siec_trakcyjna/siec_new angles {:.4f} {:.4f} {:.4f} scale {:.5f} {:.5f} {:.5f} endmodel", model, Part.angles[0], Part.angles[1], Part.angles[2],
	                   Part.scale[0], Part.scale[1], Part.scale[2]);
}

// draws the cantilever of a card on its own, as the card has it in the middle of its range A, its plane a bit aslant to the viewer
bool generate_cantilever(catenary::cantilever_catalog const &Catalog, catenary::cantilever_scheme const &Scheme, preview_settings const &Settings, std::string &Outcome)
{
	constexpr auto heading{155.0 * std::numbers::pi / 180.0};
	catenary::cantilever_result result;
	// a cantilever which doesn't go together without faults has its parts all the same
	catenary::solve_cantilever(Catalog, Scheme, catenary::cantilever_nominal_input(Scheme, 0.5 * (Scheme.reach_min + Scheme.reach_max)), result);
	std::vector<TAnimModel *> instances;
	for (auto const &placement : result.parts)
	{
		auto const part{catenary::cantilever_to_scene(placement, heading)};
		// a part without a model (a rope drawn as a solid in the scenery) is left out
		if (auto *instance{load_instance(cantilever_entry(Catalog, placement, part), {part.offset[0], part.offset[1], part.offset[2]}, Outcome)}; instance != nullptr)
			instances.push_back(instance);
	}
	std::vector<std::uint8_t> image;
	if (instances.empty() || false == GfxRenderer->Render_Preview(instances, Settings.resolution, Settings.margin, Settings.shadows, image))
	{
		Outcome = "nothing to draw";
		return false;
	}
	auto const path{editor_previews::cantilever_path(Scheme.card, Scheme.execution) + ".png"};
	auto const saved{save_png(path, image, Settings.resolution)};
	Outcome = (saved ? "" : "failed to save ") + path;
	return saved;
}

// draws a girder put together from parts, between two masts of the first socket
bool generate_girder(catenary::cantilever_catalog const &Catalog, catenary::gantry_beam const &Beam, preview_settings const &Settings, std::string &Outcome)
{
	auto skin{Catalog.beam_skin(Beam)};
	if (skin.empty())
		skin = "siec_trakcyjna/bramki_new1";
	std::vector<TAnimModel *> instances;
	for (auto const &piece : catenary::gantry_pieces(*Beam.girder, "1", "1"))
	{
		auto const entry{std::format("node -1 0 none model 0 0 0 {} {}.t3d {} endmodel", piece.reversed ? 180 : 0, piece.model, skin)};
		// X of a model is reversed when it loads
		if (auto *instance{load_instance(entry, {-piece.position, 0.0, 0.0}, Outcome)}; instance != nullptr)
			instances.push_back(instance);
	}
	std::vector<std::uint8_t> image;
	if (instances.empty() || false == GfxRenderer->Render_Preview(instances, Settings.resolution, Settings.margin, Settings.shadows, image))
	{
		Outcome = "nothing to draw";
		return false;
	}
	auto const path{editor_previews::girder_path(Beam.girder->start, skin) + ".png"};
	auto const saved{save_png(path, image, Settings.resolution)};
	Outcome = (saved ? "" : "failed to save ") + path;
	return saved;
}

// one image for each kind of the girders put together from parts, of the shortest one with 12 m or more; the number of those which failed
int generate_girders(preview_settings const &Settings, std::size_t &Saved)
{
	catenary::cantilever_catalog catalog;
	std::vector<std::string> errors;
	catalog.load("data/traction_supports.txt", errors);
	std::map<std::string, catenary::gantry_beam const *, std::less<>> kinds;
	for (auto const &[name, beam] : catalog.beams())
	{
		if (false == beam.girder.has_value() || beam.span < 12.0)
			continue;
		if (auto &chosen{kinds[beam.girder->start]}; chosen == nullptr || beam.span < chosen->span)
			chosen = &beam;
	}
	auto failures{0};
	for (auto const &[start, beam] : kinds)
	{
		std::string outcome;
		auto success{false};
		try
		{
			success = generate_girder(catalog, *beam, Settings, outcome);
		}
		catch (std::exception const &Error)
		{
			outcome = Error.what();
		}
		if (success)
			++Saved;
		else
			++failures;
		offscreen::Report(std::format("girder {}{}{}", beam->name, success ? " -> " : ": ", outcome), (false == success));
	}
	return failures;
}

// the images of all the cantilevers of the catalogue; the number of those which failed
int generate_cantilevers(preview_settings const &Settings, std::size_t &Saved)
{
	catenary::cantilever_catalog catalog;
	std::vector<std::string> errors;
	catalog.load("data/traction_cantilevers.txt", errors);
	auto failures{0};
	for (auto const &[key, scheme] : catalog.schemes())
	{
		std::string outcome;
		auto success{false};
		try
		{
			success = generate_cantilever(catalog, scheme, Settings, outcome);
		}
		catch (std::exception const &Error)
		{
			// a broken card shouldn't stop the others
			outcome = Error.what();
		}
		if (success)
			++Saved;
		else
			++failures;
		offscreen::Report(std::format("cantilever {:04d} / {}{}{}", key.first, key.second, success ? " -> " : ": ", outcome), (false == success));
	}
	return failures;
}

// draws the preview of a single node bank entry. returns: true on success
bool generate_preview(std::string const &Definition, preview_settings const &Settings, std::set<std::string, std::less<>> &Saved, std::string &Outcome)
{
	// a line of the node bank can be given as it is, with the label in front of the definition
	auto const nodestart{Definition.find("node")};
	if (nodestart == std::string::npos)
	{
		Outcome = "not a node definition";
		return false;
	}
	auto const entry{Definition.substr(nodestart)};
	auto *instance{load_instance(entry, glm::dvec3{0.0}, Outcome)};
	if (instance == nullptr)
	{
		return false;
	}

	// the model and skin, which give the name of the image, are the first two tokens after the rotation
	cParser names(entry, cParser::buffer_TEXT);
	names.getTokens(9, false);
	auto const model{names.getToken<std::string>()};
	auto const skin{names.getToken<std::string>(false)};
	// another entry with the same model and skin, but other lights or angles, gets a number; the node bank of the editor
	// counts the entries the same way to find the image
	auto path{editor_previews::variant(editor_previews::preview_path(model, skin), Saved)};
	path += ".png";

	std::vector<std::uint8_t> image;
	if ((false == GfxRenderer->Render_Preview(std::span{&instance, 1}, Settings.resolution, Settings.margin, Settings.shadows, image)) && (false == render_in_a_season(instance, Settings, image)))
	{
		Outcome = "nothing to draw";
		return false;
	}
	if (false == save_png(path, image, Settings.resolution))
	{
		Outcome = "failed to save " + path;
		return false;
	}
	Saved.emplace(path.substr(0, path.size() - 4));
	Outcome = path;
	return true;
}

// the entries to draw: the catenary catalogue, the ones given, or the whole node bank
std::vector<std::string> entries_to_draw(preview_settings const &Settings)
{
	if (Settings.catenary)
		return catenary_entries();
	if (Settings.entries.empty())
		return nodebank_entries();
	return Settings.entries;
}

} // namespace

int generate_nodebank_previews(int Argc, char *Argv[])
{
	offscreen::Prepare();
	std::jthread logservice(LogService);

	auto const finish = [&](int const Result) {
		// the log service writes out what's left before it stops
		Global.applicationQuitOrder = true;
		StopLogService();
		logservice.join();
		return Result;
	};

	preview_settings settings;
	if (false == parse_arguments(Argc, Argv, settings))
	{
		offscreen::Report("usage: " + std::string(Argv[0]) + " -generate-nodebank-previews [-entries \"node ... endmodel\" ...] [-catenary] [-resolution <pixels>] [-margin <pixels>] [-no-shadows] [-software]", true);
		return finish(1);
	}

	if (false == offscreen::StartRenderer(settings.software, settings.shadows))
	{
		return finish(1);
	}

	auto const entries{entries_to_draw(settings)};
	if (entries.empty())
	{
		offscreen::Report("no entries to draw, nodebank.txt is missing or empty", true);
		return finish(1);
	}

	std::set<std::string, std::less<>> saved;
	auto failures{0};
	for (std::size_t idx = 0; idx < entries.size(); ++idx)
	{
		std::string outcome;
		auto success{false};
		try
		{
			success = generate_preview(entries[idx], settings, saved, outcome);
		}
		catch (std::exception const &Error)
		{
			// a broken entry shouldn't stop the others
			outcome = Error.what();
		}
		if (false == success)
		{
			++failures;
		}
		offscreen::Report(std::format("[{}/{}] {}{}{}", idx + 1, entries.size(), entries[idx], success ? " -> " : ": ", outcome), (false == success));
	}
	std::size_t assembled{0};
	if (settings.catenary)
	{
		failures += generate_girders(settings, assembled);
		failures += generate_cantilevers(settings, assembled);
	}
	offscreen::Report(std::format("{} previews saved in {}{}", saved.size() + assembled, editor_previews::folder, failures > 0 ? std::format(", {} entries failed", failures) : std::string{}));

	return finish(failures > 0 ? 1 : 0);
}
