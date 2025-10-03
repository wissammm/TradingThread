#ifndef FUNCTION_THREAD_HPP
#define FUNCTION_THREAD_HPP

#include <vector>
#include <future>
#include <algorithm>
#include <iterator>
#include <stdexcept>

// Je peux avoir n'importe quel type (int, float, double, etc.)
template <typename T>
class FunctionThread {
private:
    // Je epeux avoir nimporte quel type d'iterateur
    template <typename InIter, typename OutIter>
    
    static void squared_range(InIter begin, InIter end, OutIter out) {

        // value_t est le type des elements pointes par InIter
        using value_t = typename std::iterator_traits<InIter>::value_type;
        std::transform(begin, end, out,
                       [](const value_t& v) { return v * v; });
                       //rien en capture, args, fct, le type est deduit par value_t
    }

public:
    std::vector<T> process_inplace(const std::vector<T>& data, int num_threads) {
        if (num_threads <= 0) throw std::invalid_argument("num_threads > 0 required");
        if (data.empty()) return {};

        // On ne peut pas avoir plus de threads que d'elements a traiter
        num_threads = std::min<int>(num_threads, static_cast<int>(data.size()));

        int chunk = static_cast<int>(data.size()) / num_threads;
        int rem   = static_cast<int>(data.size()) % num_threads;

        // mon vec de sortier a la meme taille que data
        std::vector<T> result(data.size());
        std::vector<std::future<void>> futures;

        // On reserve la place pour les futurs avec un maximum de num_threads
        futures.reserve(num_threads);

        int start = 0;
        for (int t = 0; t < num_threads; ++t) {
            int end = start + chunk + (t < rem ? 1 : 0);
            auto in_b = data.begin() + start;
            auto in_e = data.begin() + end;
            auto out_b = result.begin() + start;

            //         pas de copies inutiles               lancement du thread
            futures.emplace_back(std::async(std::launch::async,
                //begin end out, no args, fct
                [in_b, in_e, out_b]() {
                    squared_range(in_b, in_e, out_b);
                }
            ));
            start = end;
        }

        // On attends la fin de tout les threads 
        for (auto& f : futures) f.get();
        return result;
    }
};

#endif // FUNCTION_THREAD_HPP
