
#include <random>
#include <vector>
namespace snake {

    template<typename T>
    T const & random_choice(std::vector<T> const & v, std::mt19937& rng);

}
