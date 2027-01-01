// Copyright (c) 2026 Mikhail Grushinskiy
#pragma once
#include <openssl/evp.h>
#include <memory>
#include <stdexcept>
#include <string>
namespace bbnpack {
class Digest {
    std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)> ctx{EVP_MD_CTX_new(), EVP_MD_CTX_free};
public:
    Digest() {
        if (!ctx || EVP_DigestInit_ex(ctx.get(),EVP_sha256(),nullptr)!=1)
            throw std::runtime_error("SHA-256 initialization failed");
    }
    void add(const void* data, size_t size) {
        if (EVP_DigestUpdate(ctx.get(),data,size)!=1) throw std::runtime_error("SHA-256 update failed");
    }
    std::string finish() {
        unsigned char bytes[32];
        if (EVP_DigestFinal_ex(ctx.get(),bytes,nullptr)!=1) throw std::runtime_error("SHA-256 failed");
        std::string result;
        constexpr auto digits="0123456789abcdef";
        for(auto b:bytes) { result+=digits[b>>4]; result+=digits[b&15]; }
        return result;
    }
};
}
