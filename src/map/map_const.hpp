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

#pragma once

// Terra-media: visao maior na tela (21x15 sqm), como no WOT.
// O cliente precisa de "viewport: 10 7" no data/setup.otml.
static constexpr int32_t MAP_MAX_CLIENT_VIEW_PORT_X = 10;
static constexpr int32_t MAP_MAX_CLIENT_VIEW_PORT_Y = 7;
// Alcances de jogo do Tibia padrao (8x6): arremesso de item e fala.
// Mantidos separados para a visao maior nao mudar a jogabilidade.
static constexpr int32_t MAP_TIBIA_VIEW_PORT_X = 8;
static constexpr int32_t MAP_TIBIA_VIEW_PORT_Y = 6;
// Valores originais mantidos (11 e 11) para nao mudar alvo de monstros e alcance de magias.
static constexpr int32_t MAP_MAX_VIEW_PORT_X = 11; // min value: maxClientViewportX + 1
static constexpr int32_t MAP_MAX_VIEW_PORT_Y = 11; // min value: maxClientViewportY + 1
static_assert(MAP_MAX_VIEW_PORT_X >= MAP_MAX_CLIENT_VIEW_PORT_X + 1);
static_assert(MAP_MAX_VIEW_PORT_Y >= MAP_MAX_CLIENT_VIEW_PORT_Y + 1);

static constexpr int8_t MAP_MAX_LAYERS = 16;
static constexpr int8_t MAP_INIT_SURFACE_LAYER = 7; // (MAP_MAX_LAYERS / 2) -1
static constexpr int8_t MAP_LAYER_VIEW_LIMIT = 2;

// SECTOR_SIZE must be power of 2 value
// The bigger the SECTOR_SIZE is the less hash map collision there should be but it'll consume more memory
static constexpr int32_t SECTOR_SIZE = 16;
static constexpr int32_t SECTOR_MASK = SECTOR_SIZE - 1;
