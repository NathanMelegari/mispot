/*
 * Mispot
 * Copyright (C) Nathan Melegari
 *
 * Licensed under the GNU AGPLv3.
 * See the LICENSE file for more information.
 */

#include "server/server.hpp"
#include "client/client.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

void init_message();

int main(int argc, char *argv[]) {

	if(argc < 2) return 0;

	ServerManager serverM;
	ClientManager clientM;

	if(strcmp(argv[1], "-d") == 0) {

				init_message();	
				serverM.server_host();
	}
	else if(strcmp(argv[1], "-c") == 0) {

		if(argv[2]) {
			if(argv[3]) {
					std::string cmd;
					cmd = argv[3];

					init_message();
					clientM.client_req(argv[2], cmd.c_str());
			}
			else {
				printf("Pass the requirement action.\n");
				return -3;
			}
		}
		else {
			printf("Pass the server host/ip.\n");
			return -3;
		}
	}
	else {
		printf("Command can't recognize.\n");
		return -1;
	}


	return 0;
}

void init_message() {

	std::vector<std::string> msg = {
		"\033[35;1mMispot 1.0 - Self-hosted cloud storage server\033[0m\n",
		"Copyright (C) 2026  Nathan Melegari\n",
		"This program is free software: you can redistribute it and/or modify\n",
		"it under the terms of the GNU Affero General Public License as\n",
		"published by the Free Software Foundation, either version 3 of the\n",
		"License, or (at your option) any later version.\n\n",
		"This program is distributed in the hope that it will be useful\n",
		"but WITHOUT ANY WARRANTY; without even the implied warranty of\n",
		"MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the\n",
		"GNU Affero General Public License for more details.\n\n",
		"You should have received a copy of the GNU Affero General Public License\n",
		"along with this program.  If not, see \033[32m<https://www.gnu.org/licenses/>\033[0m.\n\n"
	};

	for(std::string line : msg) {

		printf("%s", line.c_str());
	}
}
