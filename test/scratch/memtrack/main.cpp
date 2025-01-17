
#include <collect-cxx/slist-vec.hpp>

#include <collect-cxx/common.hpp>

#include <deque>
#include <forward_list>
#include <iostream>
#include <list>
#include <numeric>
#include <typeinfo>
#include <vector>

#include <cstdlib>


template <typename T_container>
void test_()
{
    typedef T_container                                     container_t;
    typedef typename container_t::allocator_type            allocator_t;
    typedef typename container_t::value_type                value_t;

    // const bool is_slv = std::is_same<slist_vec, T_list>::value;
    const bool is_deq   =   std::is_same<container_t, std::deque<value_t, allocator_t>>::value;
    const bool is_flst  =   std::is_same<container_t, std::forward_list<value_t, allocator_t>>::value;
    const bool is_list  =   std::is_same<container_t, std::list<value_t, allocator_t>>::value;

    const bool has_back =              !is_flst;
    const bool has_cap  =   !is_deq && !is_flst && !is_list;
    const bool has_frnt =   true;
    const bool has_size =              !is_flst;

    std::cout << typeid(container_t).name() << ':' << std::endl;


    std::cout << '\t' << "construct (default):" << std::endl;
    {
        container_t c;

        if constexpr (has_cap) c.capacity();
        c.empty();
        if constexpr (has_size) c.size();

        c.get_allocator();
    }


    std::cout << '\t' << "construct (init-list):" << std::endl;
    {
        container_t c = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };

        std::accumulate(c.cbegin(), c.cend(), 0);
        std::accumulate(c.begin(), c.end(), 0);

        if constexpr (has_frnt) c.front();
        if constexpr (has_back) c.back();
    }


    std::cout << '\t' << "construct (copy):" << std::endl;
    {
        container_t c0 = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
        container_t c1(c0);
    }


    std::cout << '\t' << "construct (move):" << std::endl;
    {
        container_t c0 = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
        container_t c1(std::move(c0));
    }


    std::cout << std::endl;
}


int main(int /* argc */, char* /* argv */[])
{
    test_<std::deque<int>>();
    test_<std::forward_list<int>>();
    test_<std::list<int>>();
    test_<std::vector<int>>();

    test_<collect_cxx::slist_vec<int>>();

    return EXIT_SUCCESS;
}


/* ///////////////////////////// end of file //////////////////////////// */

