#include <iostream>
#include <random>

int main() {
    
    std::random_device rd{};
    std::seed_seq ss{rd(), rd(), rd(), rd(), rd(), rd(), rd(), rd()};
    std::mt19937 mt{ss};

    const int totalEP{1110};

    std::uniform_int_distribution ep{1, totalEP};

    for(int i{1}; i <= 40; i++)
    {
        std::cout << ep(mt) << '\t';
        if(i % 10 == 0)
            std::cout << '\n';
    }

    std::cout << '\n';
    return 0;
}
