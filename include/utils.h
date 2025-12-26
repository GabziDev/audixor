/*
 * Created by Gabzdev on 12/26/25.
 *
 * Copyright (c) Gabzdev
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef AUDIXOR_UTILS_H
#define AUDIXOR_UTILS_H

#include <vector>
#include <string>

/**
 * Convertit un vecteur de n'importe quel type en un tableau 2d
 *
 * @tparam T Type des items
 * @tparam Func Type de la fonction
 * @param items Vecteur à transformer
 * @param rowFunc Fonction
 * @return Vecteur 2D
 */
template<typename T, typename Func>
std::vector<std::vector<std::string>> vectorToTable(const std::vector<T>& items, Func rowFunc) {
    std::vector<std::vector<std::string>> table;
    table.reserve(items.size());

    for (const auto& item : items)
        table.emplace_back(rowFunc(item));

    return table;
}

#endif