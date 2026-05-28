/*
 * Mispot
 * Copyright (C) Nathan Melegari
 *
 * Licensed under the GNU AGPLv3.
 * See the LICENSE file for more information.
 */

#include "server.hpp"

#include <bits/sockaddr_storage.h>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <ios>
#include <linux/in6.h>
#include <sys/endian.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/socket.h>
#include <fstream>
#include <filesystem>
#include <arpa/inet.h>
#include <netdb.h>

void req_time();
void store_file(const std::string str, int fd);
void send_file(const std::string str, int fd);
void list_files(int fd);
void del_file(const char* str);

int ServerManager::server_host() {

	this->fd = socket(AF_INET6, SOCK_STREAM, 0);
	if(this->fd < 0) {
		fprintf(stderr, "Error Server: init socket.\n");
		return -1;
	}

	sockaddr_in6 server_addr{};

	server_addr.sin6_family = AF_INET6;
	server_addr.sin6_port = htons(3945);
	inet_pton(AF_INET6, "::", &server_addr.sin6_addr);
	
	if(bind(this->fd, (sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
		fprintf(stderr, "Error Server: bind socket.\n");
		return -3;
	}

	listen(this->fd, 5);

	if(!std::filesystem::exists("MispotStorage")) {
		std::filesystem::create_directory("MispotStorage");
	}

	while(true) {

		const char* data = "OK\0";
		char buffer[256];

		sockaddr_in6 client_addr{};
		socklen_t len = sizeof(client_addr);

		int client_fd = accept(this->fd, (sockaddr*)&client_addr, &len);
		if(client_fd <= 0) {
			fprintf(stderr, "Error Server: accept client.\n");
			return -4;
		}

		int received = recv(client_fd, buffer, sizeof(buffer), 0);
		if(received <= 0) {
			fprintf(stderr, "Error Server: receive client requisition.\n");
			return -5;
		}
		buffer[received] = '\0';

		int sent_first = send(client_fd, data, strlen(data) + 1, 0);
		if(sent_first <= 0) {
			fprintf(stderr, "Error Server: send ready res.\n");
			return -6;
		}
		else {

			if(strncmp(buffer, "--put=", 6) == 0) {
				const char* filename = buffer + 6;
				store_file(filename, client_fd);
			}
			else if(strncmp(buffer, "--get=", 6) == 0) {
				const char* filename = buffer + 6;
				send_file(filename, client_fd);
			}
			else if(strncmp(buffer, "--list", 6) == 0) {
				list_files(client_fd);
			}
			else if(strncmp(buffer, "--delete=", 9) == 0) {
				const char* filename = buffer + 9;
				del_file(filename);
			}
			else {
				fprintf(stderr, "Error Server: cannot understand command.\n");
				continue;
			}
		}

		printf("REQ: %-15s", buffer);
		req_time();

		close(client_fd);
	}

	close(this->fd);
}

void req_time() {

	auto now = std::chrono::system_clock::now();
	std::time_t oclock = std::chrono::system_clock::to_time_t(now);

	std::tm* local_hour = std::localtime(&oclock);

	printf("[%02d:%02d:%02d]\n", local_hour->tm_hour, local_hour->tm_min, local_hour->tm_sec);
}

void store_file(const std::string str, int fd) {

	uint64_t file_size;
	recv(fd, &file_size, sizeof(file_size), 0);

	std::string full_path = "MispotStorage/" + str;

	std::ofstream file(full_path);
	if(!file.is_open()) {
		fprintf(stderr, "Error Server: create file.\n");
		return;
	}
	
	char buffer[1024];
	uint64_t total = 0;

	while(total < file_size) {

		ssize_t received = recv(fd, buffer, sizeof(buffer), 0);
		if(received < 0) {
			fprintf(stderr, "Error Server: receive file.\n");
			break;
		}

		file.write(buffer, received);
		total += received;
	}

	file.close();
}

void send_file(const std::string str, int fd) {

	std::string f_name = str;
	f_name.erase(f_name.find_last_not_of("\r\n") + 1);

	std::string full_path = "MispotStorage/" + f_name;

	std::ifstream file(full_path, std::ios::binary);
	if(!file) {
		fprintf(stderr, "Error Server: send file.\n");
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

void list_files(int fd) {

	std::string full_list;

	for(const auto& entry : std::filesystem::directory_iterator("MispotStorage/")) {

		full_list += entry.path().filename().string();
		full_list += '\n';
	}

	if(full_list.empty()) {
		full_list = "EMPTY\n";
	}

	send(fd, full_list.c_str(), full_list.size(), 0);
}

void del_file(const char* str) {

	std::string storage = "MispotStorage/";
	std::string full_path = storage + str;

	std::filesystem::remove(full_path);
}
