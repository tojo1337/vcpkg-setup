#pragma once

#include <string>
#include <nlohmann/json.hpp>

struct ResponseData
{
    int userId;
    int id;
    std::string title;
    std::string body;
};

struct CommentBody
{
    int postId;
    int id;
    std::string name;
    std::string email;
    std::string body;
};

struct DemoJson
{
    std::string data;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ResponseData, userId, id, title, body)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CommentBody, postId, id, name, email, body)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(DemoJson, data)