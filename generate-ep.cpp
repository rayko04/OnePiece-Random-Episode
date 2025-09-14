#include <iostream>
#include <random>
#include <curl/curl.h>
#include <string>
#include "json/json.hpp"

using json = nlohmann::json;

//handledBytes func(Pointer to block of data, Size in bytes of each element, No of elements, Custom(user) pointer)
std::size_t writeCallBack(void* contents, std::size_t size, std::size_t nmemb, void* userp)  //userp stores addr to response
{
    std::size_t totalSize{size * nmemb};
    std::string* out{static_cast<std::string*>(userp)};     //typecast from void* to required
    out->append(static_cast<char*>(contents), totalSize); 

    return totalSize; //return total handles bytes
}


bool fetch_page(int page, std::string& response)
{
    response.clear();
    CURL *curl{};
    CURLcode result{};

    //create curl handle
    curl = curl_easy_init();
    if(!curl)   return false;

    std::string url = "https://api.jikan.moe/v4/anime/21/episodes?page=" + std::to_string(page);
    
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());                   //set URL
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallBack);       //set which function-to-call by curl
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);               //set where to write data
                                //&response is used as an argument to the parameter "userp" in callback func

    result = curl_easy_perform(curl);   //run HTTP GET request
    curl_easy_cleanup(curl);            //clean up
    return result == CURLE_OK;
}

int get_req()
{
    std::string response{};

    //Each page gives data of 100eps max
    if(!fetch_page(1, response))    
    {
        std::cerr << "Request Failed on Page 1\n";
        return 1;
    }

    //Parse 1st page and extract "last_visible_page" field.
    json first{json::parse(response)};
    int lastPage{first[0]["pagination"]["last_visible_page"]};

    if(!fetch_page(lastPage, response))    
    {
        std::cerr << "Request Failed on Last Page\n";
        return 1;
    }

    //Parse last page and extract size of its data array/field
    json last = json::parse(response);
    int episodesOnLast = last["data"].size();

    int totalEpisodes = (lastPage - 1) * 100 + episodesOnLast;

    return totalEpisodes;
}

int get_random_episode()
{
    std::random_device rd{};
    std::seed_seq ss{rd(), rd(), rd(), rd(), rd(), rd(), rd(), rd()};
    std::mt19937 mt{ss};

    const int totalEP{get_req()};

    std::uniform_int_distribution ep{1, totalEP};
    return ep(mt);
}

int main() {
   
    std::cout << get_random_episode() << '\n';
    return 0;
}
