#include <thread>
#include <chrono>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <string>
#include <iostream>
#include <boost/di.hpp>
#include <cryptopp/aes.h>
#include "./utils/demo_dep.hpp"
#include "./utils/demo_async.hpp"
#include "./utils/inf_example.hpp"
#include "./utils/b64_encoder.hpp"
#include "./utils/async_tcp_chat.hpp"
#include "./models/mislanious_structs.hpp"
#include "./store/state_machine.hpp"
#include "./models/demo_enum.hpp"

class app
{
private:
    int count_;
    b64_encoder b64_lib;
    demo_dep demo_;
    service demo_service_;
    demo_async async_timer;
    async_tcp_chat tcp_chat;

public:
    app(int count,
        b64_encoder b64_lib,
        demo_dep demo,
        service demo_service,
        demo_async timer_service,
        async_tcp_chat chat_service);
    ~app();
    void runApp();
};

app::app(
    int count,
    b64_encoder b64_encoder,
    demo_dep demo,
    service demo_service,
    demo_async timer_service,
    async_tcp_chat chat_service) : count_(count), b64_lib(b64_encoder),
                                   demo_(demo),
                                   demo_service_(demo_service),
                                   async_timer(timer_service),
                                   tcp_chat(chat_service)
{
    std::cout << "Inside main of di container" << std::endl;
    std::cout << "This is the injected value : " << count_ << std::endl;
}

app::~app() {}

void app::runApp()
{
    // std::string data;
    // std::cout << "Enter something : ";
    // std::getline(std::cin, data);
    // std::cout << "You have entered : " << data << std::endl;
    // std::string encoded = b64_lib.encode(data);
    // std::cout << "Encoded string : " << encoded << std::endl;
    // std::string decoded = b64_lib.decode(encoded);
    // std::cout << "Decoded : " << decoded << std::endl;
    // demo_.print_vals();
    // async_timer.timer_fn(5);
    async_timer.async_runner();
    tcp_chat.connect("127.0.0.1", "8080");
    try
    {
        tcp_chat.chat_app_runner();
    }
    catch (std::exception &err)
    {
        std::cerr << err.what() << std::endl;
    }
}

namespace di = boost::di;

int main()
{
    // std::cout << "Hello world here" << std::endl;
    // for (int i = 0; i < 10; i++)
    // {
    //     std::cout << "[*] current count : " << i + 1 << std::endl;
    //     std::this_thread::sleep_for(std::chrono::milliseconds(100));
    // }
    // cpr::Response response = cpr::Get(cpr::Url{"https://jsonplaceholder.typicode.com/posts/"});
    // std::string response_data = response.text;
    // std::cout << "Response data is : " << response_data << std::endl;
    // nlohmann::json json_data = nlohmann::json::parse(response_data);
    // std::vector<ResponseData> response_arr = json_data.get<std::vector<ResponseData>>();
    // std::cout << "Looping through the json array : " << std::endl;
    // for (int i = 0; i < response_arr.size(); i++)
    // {
    //     auto taken_item = response_arr.at(i);
    //     std::cout << "user id : " << taken_item.userId << " id : " << taken_item.id << " title : "
    //               << taken_item.title << " body : " << taken_item.body << std::endl;
    // }
    // cpr::Response comment_response = cpr::Get(cpr::Url{"https://jsonplaceholder.typicode.com/comments"});
    // std::string comment_list = comment_response.text;
    // nlohmann::json comment_json = nlohmann::json::parse(comment_list);
    // std::vector<CommentBody> comment_vector = comment_json.get<std::vector<CommentBody>>();
    // std::cout << "List of comments :" << std::endl;
    // for (CommentBody comment : comment_vector)
    // {
    //     std::cout << "Email : " << comment.email << " comment : " << comment.body << std::endl;
    // }
    // std::cout << "Total number of comments : " << comment_vector.size() << std::endl;
    // DemoJson demo_json;
    // demo_json.data = "Hello world here";
    // nlohmann::json demo_json_obj = demo_json;
    // std::string demo_json_str = demo_json_obj.dump();
    // std::cout << "This is the json created in here : " << demo_json_str << std::endl;
    // const char *proc_exec = std::getenv("proc_exec");
    // if (!proc_exec)
    // {
    //     proc_exec = "my_proc";
    // }
    // boost::asio::io_context io_ctx;
    // auto brk_flag = std::make_unique<std::atomic_bool>(false);
    // auto injector = di::make_injector(
    //     di::bind<int>().to(100),
    //     di::bind<int>().named(a_val{}).to(200),
    //     di::bind<int>().named(b_val{}).to(400),
    //     di::bind<iservice>.to<service>(),
    //     di::bind<boost::asio::io_context>().to(io_ctx));
    // injector.create<app>().runApp();
    state_mahine::Machine machine;
    machine.initiate();
    std::cout << "Current inner value : " << machine.get_current_value() << std::endl;
    machine.process_event(state_mahine::humiliatedEvt());
    std::cout << "Current inner value : " << machine.get_current_value() << std::endl;
    machine.process_event(state_mahine::praisedEvt());
    std::cout << "Current inner value : " << machine.get_current_value() << std::endl;
    machine.process_event(state_mahine::humiliatedEvt());
    std::cout << "Current inner value : " << machine.get_current_value() << std::endl;
    machine.process_event(state_mahine::praisedEvt("Toshi it's party time !!!"));
    std::cout << "Current inner value : " << machine.get_current_value() << std::endl;
    std::cout
        << "Vehicle value for car is : "
        << demo_enum::get_vehicle_value(demo_enum::Vehicles::car)
        << std::endl;
    return 0;
}