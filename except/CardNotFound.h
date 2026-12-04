#pragma once

#include <exception>
#include <string>

class CardNotFound : public std::exception {
    std::string message;

    public: 
        const char * what() const throw() override {
            return message.c_str();
        }
};