/*
 * Mispot
 * Copyright (C) Nathan Melegari
 *
 * Licensed under the GNU AGPLv3.
 * See the LICENSE file for more information.
 */

#include "client.hpp"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <ios>
#include <linux/in6.h>
#include <strings.h>
#include <sys/endian.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <fstream>
#include <arpa/inet.h>
#include <netdb.h>

void send_file_to_server(const char* filename, int fd);
void receive_from_server(const std::string str, int fd);

int ClientManager::client_req(const char *ip, const char *command) {

	const char* data = command;
	char buffer[256];
	char ok_msg[3];

	this->fd = socket(AF_INET6, SOCK_STREAM, 0);
	if(this->fd <= 0) {
		fprintf(stderr, "Error Client: init socket.\n");
		return -1;
	}

	sockaddr_in6 client_addr{};

	client_addr.sin6_family = AF_INET6;
	client_addr.sin6_port = htons(3945);
	inet_pton(AF_INET6, ip, &client_addr.sin6_addr);

	if(connect(this->fd, (sockaddr*)&client_addr, sizeof(client_addr)) < 0) {
		fprintf(stderr, "Error Client: connect to server.\n");
		return -2;
	}

	send(this->fd, data, strlen(data) + 1, 0);
	int received = recv(this->fd, ok_msg, sizeof(ok_msg), 0);
        if(received <= 0) {
                fprintf(stderr, "Error Client: receive from server.\n");
                return -4;
        }

        buffer[received] = '\0';

	if(strcmp(buffer, "OK") != 0) return -5;

	if(strncmp(data, "--put=", 6) == 0) {
		const char* filename = data + 6;
		send_file_to_server(filename, this->fd);
	}
	if(strncmp(data, "--get=", 6) == 0) {
		const char* filename = data + 6;
		receive_from_server(filename, this->fd);
	}

	for(int i = 0; i < strlen(buffer); i++) {

		printf("RES: %c", buffer[i]);
	}

	close(this->fd);

	return 1;
}

void send_file_to_server(const char* filename, int fd) {

	std::string clean_name = filename;
	clean_name.erase(clean_name.find_last_not_of("\r\n") + 1);

	std::ifstream file(clean_name, std::ios::binary);
	if(!file) {
		fprintf(stderr, "Error Client: send file.\n");
		return;
	}

	file.seekg(0, std::ios::end);
	uint64_t file_size = file.tellg();
	file.seekg(0);

	send(fd, &file_size, sizeof(file_size), 0);

	char buffer[1024];

	while(file) {

		file.read(buffer, sizeof(buffer));

		std::streamsize bytes = file.gcount();

		if(bytes > 0) {
			send(fd, buffer, bytes, 0);
		}
	}

	file.close();
}

void receive_from_server(const std::string str, int fd) {

	uint64_t file_size;
	recv(fd, &file_size, sizeof(file_size), 0);

	char path_buffer[1024];
	getcwd(path_buffer, sizeof(path_buffer));

	std::string clean_name = std::filesystem::path(str).filename().string();
	std::string full_path = std::string(path_buffer) + "/" + clean_name;

	std::ofstream file(full_path);
	if(!file) {
		fprintf(stderr, "Error Client: to receive file.\n");
		return;
	}

	char buffer[1024];
	uint64_t total = 0;

	while(total < file_size) {

		ssize_t received = recv(fd, buffer, sizeof(buffer), 0);
		if(received <= 0) {
			fprintf(stderr, "Error Client: to receive file.\n");
			break;
		}

		file.write(buffer, received);
		total += received;
	}

	file.close();
}
