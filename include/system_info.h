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
#ifndef AUDIXOR_SYSTEM_INFO_H
#define AUDIXOR_SYSTEM_INFO_H

#include <map>
#include <string>

/// Informations sur le systeme
struct System {
    std::string os = "N/A";            // Nom du systeme
    std::string osName = "N/A";        // Nom de la distribution
    std::string osVersion = "N/A";     // Version de la distribution
    std::string osID = "N/A";          // id de la distribution
    std::string osVersionID = "N/A";   // id de la version de la distribution
    std::string kernelVersion = "N/A"; // Version du kernel
};

/**
 * Retourne le temps de marche du systeme en secondes
 *
 * @return double Uptime en secondes, ou si erreur -1
 */
double getUptime();

/**
 * Retourne chaque ligne du fichier /etc/os-release
 *
 * exemple : getOSRelease()["NAME"] = "Ubuntu"
 *
 * @return std::map<std::string, std::string> infos du fichier /etc/os-release
 */
std::map<std::string, std::string> getOSRelease();

/**
 * Retourne les info du systeme (Distribution, Version et Kernel)
 *
 * @return System Structure System
 */
System getOS();

#endif