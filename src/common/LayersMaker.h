//
// Created by azrotho on 28/12/2026.
//

#ifndef STANK_LAYERSMAKER_H
#define STANK_LAYERSMAKER_H
#include <iostream>
#include <gf/Color.h>
#include <gf/Tmx.h>
#include <gf/TmxOps.h>

struct LayersMaker : public gf::TmxVisitor {

	void visitTileLayer(const gf::TmxLayers& map, const gf::TmxTileLayer& layer) override {
		if (!layer.visible) {
			return;
		}

		std::cout << "Parsing layer '" << layer.name << "'\n";

		layers.emplace_back(gf::makeTileLayer(map, layer, resources));
	}

	void visitObjectLayer([[maybe_unused]] const gf::TmxLayers& map, const gf::TmxObjectLayer& layer) override {
		if (!layer.visible) {
			return;
		}

		if (objects != nullptr) {
			return;
		}

		color = gf::Color::fromRgba32(layer.color);
		objects = &layer.objects;
	}


	gf::ResourceManager resources;
	std::vector<gf::TileLayer> layers;

	gf::Color4f color;
	const std::vector<std::unique_ptr<gf::TmxObject>> *objects = nullptr;
};

#endif //STANK_LAYERSMAKER_H
