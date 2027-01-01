/*
This Source Code Form is subject to the
terms of the Mozilla Public License, v.
2.0. If a copy of the MPL was not
distributed with this file, You can
obtain one at
http://mozilla.org/MPL/2.0/.
*/

// The gallery of the catenary tool: the poles, the masts of the gantries and the families of cantilevers as pictures, filtered by
// their kind, by what is typed and by the height, one click picks. The pictures are made by eu07 -generate-nodebank-previews -catenary

#include "stdafx.h"
#include "application/editormodecatenary.h"
#include "application/editormodeshared.h"
#include "editor/editorFormat.hpp"
#include "editor/editorPreviews.hpp"
#include "utilities/globalsession.h"
#include "world/catenary_catalog.h"
#include "world/catenary_scene.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace
{

// the letters of Text small, for the filter (the letters of the basic alphabet only)
std::string smallLetters(std::string_view const Text)
{
	std::string result{Text};
	std::ranges::transform(result, result.begin(), [](unsigned char const letter) { return static_cast<char>(std::tolower(letter)); });
	return result;
}

// the size of the section: along the track and across it, in millimetres; empty when the catalogue doesn't have it
std::string sectionText(double const Width, double const Depth)
{
	if (Width <= 0.0 || Depth <= 0.0)
		return {};
	return format("%.0f x %.0f mm", 1000.0 * Width, 1000.0 * Depth);
}

// what is written about a pole or a mast: every one the same way, kind, section, height, what isn't known left out
std::string itemText(std::array<std::string, 3> const &Words)
{
	std::string text;
	for (auto const &word : Words)
		if (false == word.empty())
			text += (text.empty() ? "" : " \xc2\xb7 ") + word;
	return text;
}

std::string heightText(double const Height)
{
	return Height > 0.0 ? format("%.2f m", Height) : std::string{};
}

} // namespace

bool catenary_editor::gallery_filter::takes(gallery_item const &Item) const
{
	if (false == kind.empty() && Item.kind != kind)
		return false;
	if (height > 0.0f && Item.height < height)
		return false;
	return text.empty() || smallLetters(Item.name + " " + Item.text).find(smallLetters(text)) != std::string::npos;
}

std::uint64_t catenary_editor::catenary_card_preview(std::vector<int> const &Cards)
{
	auto const *catalog{catenary_scene_catalog()};
	if (catalog == nullptr)
		return 0;
	if (m_previews == nullptr)
		m_previews = std::make_shared<editor_previews::image_cache>(512, 128);
	for (auto const card : Cards)
	{
		if (catalog->scheme(card, m_catenary.execution) != nullptr)
			return m_previews->image(editor_previews::cantilever_path(card, m_catenary.execution) + ".png");
		// the card hasn't the execution of the panel: its first one
		if (auto const first{catalog->schemes().lower_bound({card, 0})}; first != catalog->schemes().end() && first->first.first == card)
			return m_previews->image(editor_previews::cantilever_path(card, first->first.second) + ".png");
	}
	return 0;
}

void catenary_editor::catenary_card_tooltip(std::vector<int> const &Cards, std::string const &Text)
{
	auto const texture{catenary_card_preview(Cards)};
	if (texture == 0 && Text.empty())
		return;
	ImGui::BeginTooltip();
	if (false == Text.empty())
		ImGui::TextUnformatted(Text.c_str());
	if (texture != 0)
	{
		auto const side{240.0f * std::max(1.0f, Global.ui_scale)};
		ImGui::Image(static_cast<ImTextureID>(texture), ImVec2(side, side));
	}
	ImGui::EndTooltip();
}

void catenary_editor::render_gallery_filters(std::vector<gallery_item> const &Items)
{
	auto const scale{std::max(1.0f, Global.ui_scale)};
	ImGui::SetNextItemWidth(200.0f * scale);
	std::array<char, 64> typed{};
	m_gallery.text.copy(typed.data(), typed.size() - 1);
	if (ImGui::InputTextWithHint("##gallery_text", STR_C("number, kind, size"), typed.data(), typed.size()))
		m_gallery.text = typed.data();
	// the kinds the list has, in its order
	std::vector<std::string> kinds;
	for (auto const &item : Items)
		if (false == item.kind.empty() && std::ranges::find(kinds, item.kind) == kinds.end())
			kinds.push_back(item.kind);
	if (std::ranges::find(kinds, m_gallery.kind) == kinds.end())
		m_gallery.kind.clear();
	if (false == kinds.empty())
	{
		ImGui::SameLine();
		ImGui::SetNextItemWidth(200.0f * scale);
		if (auto const all{STR("all kinds")}; ImGui::BeginCombo("##gallery_kind", m_gallery.kind.empty() ? all.c_str() : m_gallery.kind.c_str()))
		{
			if (ImGui::Selectable(all.c_str(), m_gallery.kind.empty()))
				m_gallery.kind.clear();
			for (auto const &kind : kinds)
				if (ImGui::Selectable(kind.c_str(), kind == m_gallery.kind))
					m_gallery.kind = kind;
			ImGui::EndCombo();
		}
	}
	// the lists without heights have no use of the filter by them
	if (std::ranges::none_of(Items, [](gallery_item const &Item) { return Item.height > 0.0; }))
	{
		m_gallery.height = 0.0f;
		return;
	}
	ImGui::SameLine();
	ImGui::SetNextItemWidth(160.0f * scale);
	ImGui::SliderFloat(STR_C("Top from (m)"), &m_gallery.height, 0.0f, 14.0f, "%.1f");
}

bool catenary_editor::render_gallery_picture(gallery_item const &Item, bool const Selected, float const Side)
{
	ImGui::PushID(Item.index);
	ImGui::BeginGroup();
	auto const corner{ImGui::GetCursorScreenPos()};
	auto const lines{2.0f * ImGui::GetTextLineHeightWithSpacing()};
	auto const clicked{ImGui::Selectable("##picture", Selected, ImGuiSelectableFlags_None, ImVec2(Side, Side + lines))};
	if (Selected && ImGui::IsWindowAppearing())
		ImGui::SetScrollHereY(0.5f);
	// only the pictures in view are read
	if (ImGui::IsItemVisible())
	{
		auto const texture{Item.cards.empty() ? catenary_preview(Item.name) : catenary_card_preview(Item.cards)};
		auto *draw{ImGui::GetWindowDrawList()};
		ImVec2 const end{corner.x + Side, corner.y + Side};
		if (texture != 0)
			draw->AddImage(static_cast<ImTextureID>(texture), corner, end);
		else
			draw->AddRect(corner, end, ImGui::GetColorU32(ImGuiCol_Border));
		draw->PushClipRect(corner, ImVec2{end.x, end.y + lines}, true);
		draw->AddText(ImVec2{corner.x, end.y}, ImGui::GetColorU32(ImGuiCol_Text), Item.name.c_str());
		draw->AddText(ImVec2{corner.x, end.y + ImGui::GetTextLineHeightWithSpacing()}, ImGui::GetColorU32(ImGuiCol_TextDisabled), Item.text.c_str());
		draw->PopClipRect();
	}
	if (ImGui::IsItemHovered())
		ImGui::SetTooltip("%s\n%s", Item.name.c_str(), Item.text.c_str());
	ImGui::EndGroup();
	ImGui::PopID();
	return clicked;
}

int catenary_editor::render_gallery_window(char const *Id, std::vector<gallery_item> const &Items, int const Chosen)
{
	auto const &display{ImGui::GetIO().DisplaySize};
	ImGui::SetNextWindowSize(ImVec2(0.6f * display.x, 0.75f * display.y), ImGuiCond_Appearing);
	if (false == ImGui::BeginPopup(Id))
		return -1;
	render_gallery_filters(Items);
	ImGui::Separator();
	auto picked{-1};
	if (ImGui::BeginChild("##pictures"))
	{
		auto const side{170.0f * std::max(1.0f, Global.ui_scale)};
		auto const columns{std::max(1, static_cast<int>(ImGui::GetContentRegionAvail().x / (side + ImGui::GetStyle().ItemSpacing.x)))};
		auto place{0};
		for (auto const &item : Items)
		{
			if (false == m_gallery.takes(item))
				continue;
			if (place % columns != 0)
				ImGui::SameLine();
			if (render_gallery_picture(item, item.index == Chosen, side))
				picked = item.index;
			++place;
		}
		if (place == 0)
			ImGui::TextDisabled("%s", STR_C("Nothing fits the filters"));
	}
	ImGui::EndChild();
	if (picked >= 0)
		ImGui::CloseCurrentPopup();
	ImGui::EndPopup();
	return picked;
}

namespace
{
// the button of a gallery in the row of the list before it, in a row of its own where that one has no room left
bool galleryButton()
{
	auto const *label{STR_C("Gallery...")};
	ImGui::SameLine();
	if (ImGui::GetContentRegionAvail().x < ImGui::CalcTextSize(label).x + 2.0f * ImGui::GetStyle().FramePadding.x)
		ImGui::NewLine();
	return ImGui::SmallButton(label);
}
} // namespace

bool catenary_editor::render_catenary_gallery(char const *Id, std::vector<std::string> const &Names, int &Chosen, std::function<bool(std::string const &)> const &Show)
{
	auto const *catalog{catenary_scene_catalog()};
	if (catalog == nullptr || Names.empty())
		return false;
	ImGui::PushID(Id);
	if (galleryButton())
		ImGui::OpenPopup("gallery");
	auto picked{-1};
	if (ImGui::IsPopupOpen("gallery"))
	{
		auto const &structures{catenary_scene_structures()};
		std::vector<gallery_item> items;
		for (auto index{0}; index < static_cast<int>(Names.size()); ++index)
		{
			auto const &name{Names[index]};
			if (Show && false == Show(name))
				continue;
			gallery_item item;
			item.name = name;
			item.index = index;
			if (auto const *group{structures.polegroup_of(name)}; group != nullptr)
				item.kind = catenary::polegroup_kind(group->title);
			std::string section;
			if (auto const *pole{catalog->pole(name)}; pole != nullptr)
			{
				item.height = pole->top;
				section = sectionText(pole->width, pole->depth_base);
			}
			else if (auto const *mast{catalog->mast(name)}; mast != nullptr)
			{
				item.height = mast->height;
				section = sectionText(mast->width, mast->length);
			}
			item.text = itemText({item.kind, section, heightText(item.height)});
			items.push_back(std::move(item));
		}
		picked = render_gallery_window("gallery", items, Chosen);
	}
	ImGui::PopID();
	if (picked < 0 || picked == Chosen)
		return false;
	Chosen = picked;
	return true;
}

bool catenary_editor::render_cantilever_gallery()
{
	auto &tool{m_catenary};
	auto const &structures{catenary_scene_structures()};
	ImGui::PushID("catenary_families_gallery");
	if (galleryButton())
		ImGui::OpenPopup("gallery");
	auto picked{-1};
	if (ImGui::IsPopupOpen("gallery"))
	{
		std::vector<gallery_item> items;
		auto chosen{-1};
		for (auto index{0}; auto const &family : structures.families())
		{
			auto const place{index++};
			auto const *group{structures.group(family.group)};
			if (group == nullptr || group->category != tool.catalog_kind || family.cards.empty())
				continue;
			if (family.id == tool.catalog_family)
				chosen = place;
			items.push_back({family.title, group->title, group->title, 0.0, place, family.cards});
		}
		picked = render_gallery_window("gallery", items, chosen);
	}
	ImGui::PopID();
	if (picked < 0)
		return false;
	auto const &family{structures.families()[picked]};
	tool.catalog_group = family.group;
	tool.catalog_family = family.id;
	tool.catalog_card = 0;
	tool.stagger_own = false;
	return true;
}
