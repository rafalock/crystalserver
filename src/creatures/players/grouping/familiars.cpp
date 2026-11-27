////////////////////////////////////////////////////////////////////////
// Crystal Server - an opensource roleplaying game
////////////////////////////////////////////////////////////////////////
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.
////////////////////////////////////////////////////////////////////////

#include "creatures/players/grouping/familiars.hpp"

#include "config/configmanager.hpp"
#include "lib/di/container.hpp"
#include "utils/pugicast.hpp"
#include "utils/tools.hpp"
#include <creatures/creatures_definitions.hpp>
#include "creatures/players/vocations/vocation.hpp"

std::vector<std::shared_ptr<Familiar>> familiars[VOCATION_LAST + 1];

// Terra-media/WOT: vocacoes com id acima de VOCATION_LAST (promocoes extras) usam os familiares da vocacao base.
// Sem isso, familiars[vocation] le fora do array e derruba o servidor ao abrir a janela de outfit.
static uint16_t familiarVocationIndex(uint16_t vocation) {
	if (vocation <= VOCATION_LAST) {
		return vocation;
	}
	const auto &voc = g_vocations().getVocation(vocation);
	if (voc) {
		const uint16_t base = voc->getBaseId();
		if (base <= VOCATION_LAST) {
			return base;
		}
	}
	return VOCATION_NONE;
}

Familiars &Familiars::getInstance() {
	return inject<Familiars>();
}

bool Familiars::reload() {
	for (auto &familiarsVector : familiars) {
		familiarsVector.clear();
	}
	return loadFromXml();
}

std::vector<std::shared_ptr<Familiar>> &Familiars::getFamiliars(uint16_t vocation) {
	return familiars[familiarVocationIndex(vocation)];
}

bool Familiars::loadFromXml() {
	pugi::xml_document doc;
	const auto folder = g_configManager().getString(CORE_DIRECTORY) + "/XML/familiars.xml";
	const pugi::xml_parse_result result = doc.load_file(folder.c_str());
	if (!result) {
		g_logger().error("Failed to load Familiars");
		printXMLError(__FUNCTION__, folder, result);
		return false;
	}

	for (const auto &familiarsNode : doc.child("familiars").children()) {
		pugi::xml_attribute attr;
		if ((attr = familiarsNode.attribute("enabled") && !attr.as_bool())) {
			continue;
		}

		if (!((attr = familiarsNode.attribute("vocation")))) {
			g_logger().warn("[Familiars::loadFromXml] - Missing familiar vocation.");
			continue;
		}

		auto vocation = pugi::cast<uint16_t>(attr.value());
		if (vocation > VOCATION_LAST) {
			g_logger().warn("[Familiars::loadFromXml] - Invalid familiar vocation {}", vocation);
			continue;
		}

		pugi::xml_attribute lookTypeAttribute = familiarsNode.attribute("lookType");
		if (!lookTypeAttribute) {
			g_logger().warn("[Familiars::loadFromXml] - Missing looktype on familiar.");
			continue;
		}

		familiars[vocation].emplace_back(std::make_shared<Familiar>(
			familiarsNode.attribute("name").as_string(),
			pugi::cast<uint16_t>(lookTypeAttribute.value()),
			familiarsNode.attribute("premium").as_bool(),
			familiarsNode.attribute("unlocked").as_bool(true),
			familiarsNode.attribute("type").as_string()
		));
	}
	for (uint16_t vocation = VOCATION_NONE; vocation <= VOCATION_LAST; ++vocation) {
		familiars[vocation].shrink_to_fit();
	}
	return true;
}

std::shared_ptr<Familiar> Familiars::getFamiliarByLookType(uint16_t vocation, uint16_t lookType) const {
	vocation = familiarVocationIndex(vocation);
	if (auto it = std::ranges::find_if(familiars[vocation], [lookType](const auto &familiar_it) {
			return familiar_it->lookType == lookType;
		});
	    it != familiars[vocation].end()) {
		return *it;
	}
	return nullptr;
}
