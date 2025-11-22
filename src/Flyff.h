#ifndef FLYFF_H
#define FLYFF_H

#include <cpprest/http_client.h>
#include <cpprest/json.h>
#include <pplx/pplx.h>
#include <iostream>
#include <string>
#include <vector>

using namespace web;
using namespace web::http;
using namespace web::http::client;

class Flyff {
private:
    std::string api_base = "https://api.flyff.com";
    http_client_config client_config;
    
    http_request create_request(const std::string& endpoint, const std::string& method, const std::string& data = "") {
        http_request request;
        
        if (method == "GET") {
            request.set_method(methods::GET);
        } else if (method == "POST") {
            request.set_method(methods::POST);
        } else if (method == "PUT") {
            request.set_method(methods::PUT);
        } else if (method == "DEL") {
            request.set_method(methods::DEL);
        }
        
        request.set_request_uri(utility::conversions::to_string_t(endpoint));
        
        // Set headers
        request.headers().add(U("Host"), U("api.flyff.com"));
        request.headers().add(U("Content-Type"), U("aplication-json"));
        request.headers().add(U("User-Agent"), U("Mozilla/5.0 (X11; Linux x86_64; rv:109.0) Gecko/20100101 Firefox/115.0"));
        
        if (!data.empty() && (method == "POST" || method == "PUT")) {
            request.set_body(data);
        }
        
        return request;
    }
    
    std::string build_query_params(const std::map<std::string, std::string>& params) {
        if (params.empty()) return "";
        
        std::string query = "?";
        bool first = true;
        for (const auto& param : params) {
            if (!param.second.empty()) {
                if (!first) query += "&";
                // Кодируем значения параметров
                auto encoded_value = web::uri::encode_data_string(utility::conversions::to_string_t(param.second));
                query += param.first + "=" + utility::conversions::to_utf8string(encoded_value);
                first = false;
            }
        }
        return query;
    }
    
    pplx::task<json::value> make_api_call(const std::string& endpoint, const std::string& method, const std::string& data = "") {
        http_client client(utility::conversions::to_string_t(api_base), client_config);
        auto request = create_request(endpoint, method, data);

        return client.request(request)
            .then([](http_response response) {
                if (response.status_code() == status_codes::OK) {
                    return response.extract_json();
                } else {
                    json::value error_obj;
                    error_obj[U("error")] = json::value::string(
                        U("HTTP Error: ") + utility::conversions::to_string_t(std::to_string(response.status_code())));
                    error_obj[U("success")] = json::value::boolean(false);
                    return pplx::task_from_result(error_obj);
                }
            })
            .then([](pplx::task<json::value> previousTask) {
                try {
                    return previousTask.get();
                } catch (const std::exception& e) {
                    json::value error_obj;
                    error_obj[U("error")] = json::value::string(
                        U("Exception: ") + utility::conversions::to_string_t(e.what()));
                    error_obj[U("success")] = json::value::boolean(false);
                    return error_obj;
                }
            });
    }

public:
    Flyff(){
        client_config.set_validate_certificates(false);
    }
    pplx::task<json::value> get_class() {
        return make_api_call("/class","GET");
    }

    pplx::task<json::value> get_class_info(const std::string& classId) {
        return make_api_call("/class/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(classId))),"GET");
    }

    pplx::task<json::value> get_class_skill_tree(const std::string& filename) {
        return make_api_call("/image/class/tree/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(filename))),"GET");
    }

    pplx::task<json::value> get_class_icon(const std::string& style,const std::string& filename) {
        return make_api_call("/image/class/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(style))) +"/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(filename))),"GET");
    }

    pplx::task<json::value> get_worlds() {
        return make_api_call("/world","GET");
    }

    pplx::task<json::value> get_world_info(const std::string& itemId) {
        return make_api_call("/world/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(itemId))),"GET");
    }

    pplx::task<json::value> get_monsters() {
        return make_api_call("/monster","GET");
    }

    pplx::task<json::value> get_monster_info(const std::string& itemId) {
        return make_api_call("/monster/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(itemId))),"GET");
    }

    pplx::task<json::value> get_monster_icon(const std::string& filename) {
        return make_api_call("/image/monster/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(filename))),"GET");
    }

    pplx::task<json::value> get_items() {
        return make_api_call("/item","GET");
    }

    pplx::task<json::value> get_item_info(const std::string& itemId) {
        return make_api_call("/item/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(itemId))),"GET");
    }

    pplx::task<json::value> get_item_icon(const std::string& filename) {
        return make_api_call("/image/item/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(filename))),"GET");
    }

    pplx::task<json::value> get_equipsets() {
        return make_api_call("/equipset","GET");
    }

    pplx::task<json::value> get_equipset_info(const std::string& equipsetId) {
        return make_api_call("/equipset/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(equipsetId))),"GET");
    }

    pplx::task<json::value> get_skills() {
        return make_api_call("/skill","GET");
    }

    pplx::task<json::value> get_skills_info(const std::string& skillId) {
        return make_api_call("/skill/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(skillId))),"GET");
    }

    pplx::task<json::value> get_skill_icon(const std::string& style,const std::string& filename) {
        return make_api_call("/image/skill/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(style))) + "/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(filename))),"GET");
    }

    pplx::task<json::value> get_partyskill() {
        return make_api_call("/partyskill","GET");
    }

    pplx::task<json::value> get_partyskill_info(const std::string& partyskillId) {
        return make_api_call("/partyskill/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(partyskillId))),"GET");
    }

    pplx::task<json::value> get_npc() {
        return make_api_call("/npc","GET");
    }

    pplx::task<json::value> get_nps_info(const std::string& npcId) {
        return make_api_call("/npc/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(npcId))),"GET");
    }

    pplx::task<json::value> get_image_dialog_npc(const std::string& filename) {
        return make_api_call("/image/npc/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(filename))),"GET");
    }

    pplx::task<json::value> get_quest_by_id(const std::string& questId) {
        return make_api_call("/quest/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(questId))),"GET");
    }

    pplx::task<json::value> get_pk() {
        return make_api_call("/pk","GET");
    }

    pplx::task<json::value> get_achievement() {
        return make_api_call("/achievement","GET");
    }

    pplx::task<json::value> get_achievement_by_id(const std::string& achievementId) {
        return make_api_call("/achievement/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(achievementId))),"GET");
    }

    pplx::task<json::value> upgrade_level_bonus() {
        return make_api_call("/upgradelevelbonus","GET");
    }

    pplx::task<json::value> get_skill_awake() {
        return make_api_call("/skillawake","GET");
    }

    pplx::task<json::value> get_stat_awake() {
        return make_api_call("/statawake","GET");
    }

    pplx::task<json::value> get_raisedpet() {
        return make_api_call("/raisedpet","GET");
    }

    pplx::task<json::value> get_dungeons() {
        return make_api_call("/dungeon","GET");
    }

    pplx::task<json::value> get_exchange_menus() {
        return make_api_call("/exchangemenus","GET");
    }

    pplx::task<json::value> get_all_housing_templates() {
        return make_api_call("/housing/templates/","GET");
    }

    pplx::task<json::value> get_housing_templates(const std::string& templateId) {
        return make_api_call("/housing/templates/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(templateId))),"GET");
    }

    pplx::task<json::value> get_image_by_filename(const std::string& filename) {
        return make_api_call("/image/housing/" + utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(filename))),"GET");
    }
};

#endif
