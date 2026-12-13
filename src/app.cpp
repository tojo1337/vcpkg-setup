#include <thread>
#include <chrono>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <string>
#include <iostream>
#include <cryptopp/aes.h>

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

int main()
{
    std::cout << "Hello world here" << std::endl;
    for (int i = 0; i < 10; i++)
    {
        std::cout << "[*] current count : " << i + 1 << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    cpr::Response response = cpr::Get(cpr::Url{"https://jsonplaceholder.typicode.com/posts/"});
    std::string response_data = response.text;
    std::cout << "Response data is : " << response_data << std::endl;
    nlohmann::json json_data = nlohmann::json::parse(response_data);
    std::vector<ResponseData> response_arr = json_data.get<std::vector<ResponseData>>();
    std::cout << "Looping through the json array : " << std::endl;
    for (int i = 0; i < response_arr.size(); i++)
    {
        auto taken_item = response_arr.at(i);
        std::cout << "user id : " << taken_item.userId << " id : " << taken_item.id << " title : "
                  << taken_item.title << " body : " << taken_item.body << std::endl;
    }
    cpr::Response comment_response = cpr::Get(cpr::Url{"https://jsonplaceholder.typicode.com/comments"});
    std::string comment_list = comment_response.text;
    nlohmann::json comment_json = nlohmann::json::parse(comment_list);
    std::vector<CommentBody> comment_vector = comment_json.get<std::vector<CommentBody>>();
    std::cout << "List of comments :" << std::endl;
    for (CommentBody comment : comment_vector)
    {
        std::cout << "Email : " << comment.email << " comment : " << comment.body << std::endl;
    }
    std::cout << "Total number of comments : " << comment_vector.size() << std::endl;
    DemoJson demo_json;
    demo_json.data = "Hello world here";
    nlohmann::json demo_json_obj = demo_json;
    std::string demo_json_str = demo_json_obj.dump();
    std::cout << "This is the json created in here : " << demo_json_str << std::endl;
    const char * proc_exec = std::getenv("proc_exec");
    if(!proc_exec){
        proc_exec = "my_proc";
    }
    return 0;
}