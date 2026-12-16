#include <algorithm>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

#include <log_network_parameters.h>
#include <test_neuronal_net.h>

namespace
{
double random_standard_normal()
{
    static std::mt19937_64 rng{std::random_device{}()};
    static std::normal_distribution<double> normal_dist{0.0, 1.0};
    return normal_dist(rng);
}

Network::Vector random_vector(const std::size_t n)
{
    Network::Vector result(n);
    for (auto& value : result)
    {
        value = random_standard_normal();
    }
    return result;
}

Network::Matrix random_matrix(const std::size_t rows, const std::size_t cols)
{
    Network::Matrix result(rows, Network::Vector(cols));
    for (auto& row : result)
    {
        for (auto& value : row)
        {
            value = random_standard_normal();
        }
    }
    return result;
}

Network::Vector zeros_vector(const std::size_t n)
{
    return Network::Vector(n, 0.0);
}

Network::Matrix zeros_matrix(const std::size_t rows, const std::size_t cols)
{
    return Network::Matrix(rows, Network::Vector(cols, 0.0));
}

Network::Vector vector_add(const Network::Vector& lhs, const Network::Vector& rhs)
{
    Network::Vector result(lhs.size(), 0.0);
    for (std::size_t i = 0; i < lhs.size(); ++i)
    {
        result[i] = lhs[i] + rhs[i];
    }
    return result;
}

Network::Vector vector_sub(const Network::Vector& lhs, const Network::Vector& rhs)
{
    Network::Vector result(lhs.size(), 0.0);
    for (std::size_t i = 0; i < lhs.size(); ++i)
    {
        result[i] = lhs[i] - rhs[i];
    }
    return result;
}

Network::Vector vector_mul(const Network::Vector& lhs, const Network::Vector& rhs)
{
    Network::Vector result(lhs.size(), 0.0);
    for (std::size_t i = 0; i < lhs.size(); ++i)
    {
        result[i] = lhs[i] * rhs[i];
    }
    return result;
}

Network::Vector vector_scalar_mul(const Network::Vector& lhs, const double scalar)
{
    Network::Vector result(lhs.size(), 0.0);
    for (std::size_t i = 0; i < lhs.size(); ++i)
    {
        result[i] = lhs[i] * scalar;
    }
    return result;
}

Network::Matrix matrix_add(const Network::Matrix& lhs, const Network::Matrix& rhs)
{
    Network::Matrix result = lhs;
    for (std::size_t r = 0; r < lhs.size(); ++r)
    {
        for (std::size_t c = 0; c < lhs[r].size(); ++c)
        {
            result[r][c] += rhs[r][c];
        }
    }
    return result;
}

Network::Matrix matrix_sub(const Network::Matrix& lhs, const Network::Matrix& rhs)
{
    Network::Matrix result = lhs;
    for (std::size_t r = 0; r < lhs.size(); ++r)
    {
        for (std::size_t c = 0; c < lhs[r].size(); ++c)
        {
            result[r][c] -= rhs[r][c];
        }
    }
    return result;
}

Network::Matrix matrix_scalar_mul(const Network::Matrix& lhs, const double scalar)
{
    Network::Matrix result = lhs;
    for (auto& row : result)
    {
        for (auto& value : row)
        {
            value *= scalar;
        }
    }
    return result;
}

Network::Vector matrix_vector_mul(const Network::Matrix& matrix, const Network::Vector& vector)
{
    Network::Vector result(matrix.size(), 0.0);
    for (std::size_t r = 0; r < matrix.size(); ++r)
    {
        result[r] = std::inner_product(matrix[r].begin(), matrix[r].end(), vector.begin(), 0.0);
    }
    return result;
}

Network::Matrix transpose(const Network::Matrix& matrix)
{
    if (matrix.empty())
    {
        return {};
    }

    Network::Matrix result(matrix[0].size(), Network::Vector(matrix.size(), 0.0));
    for (std::size_t r = 0; r < matrix.size(); ++r)
    {
        for (std::size_t c = 0; c < matrix[r].size(); ++c)
        {
            result[c][r] = matrix[r][c];
        }
    }
    return result;
}

Network::Matrix outer_product(const Network::Vector& lhs, const Network::Vector& rhs)
{
    Network::Matrix result(lhs.size(), Network::Vector(rhs.size(), 0.0));
    for (std::size_t r = 0; r < lhs.size(); ++r)
    {
        for (std::size_t c = 0; c < rhs.size(); ++c)
        {
            result[r][c] = lhs[r] * rhs[c];
        }
    }
    return result;
}

std::size_t argmax(const Network::Vector& values)
{
    return static_cast<std::size_t>(std::distance(values.begin(), std::max_element(values.begin(), values.end())));
}
}

Network::Network(const std::vector<std::size_t>& sizes)
    : num_layers(sizes.size())
    , sizes(sizes)
{
    if (sizes.size() >= 2)
    {
        biases.reserve(sizes.size() - 1U);
        weights.reserve(sizes.size() - 1U);

        for (std::size_t layer_index = 1; layer_index < sizes.size(); ++layer_index)
        {
            const auto y = sizes[layer_index];
            const auto x = sizes[layer_index - 1U];

            biases.push_back(random_vector(y));
            weights.push_back(random_matrix(y, x));
        }
    }

    log_network_parameters(*this);
}

Network::Vector Network::feedforward(Vector a) const
{
    for (std::size_t i = 0; i < biases.size(); ++i)
    {
        a = vector_add(matrix_vector_mul(weights[i], a), biases[i]);
        std::transform(a.begin(), a.end(), a.begin(), sigmoid);
    }
    return a;
}

void Network::SGD(
    std::vector<TrainingSample>& training_data,
    const std::size_t epochs,
    const std::size_t mini_batch_size,
    const double eta,
    const std::vector<TestSample>* test_data)
{
    if (mini_batch_size == 0)
    {
        throw std::invalid_argument("mini_batch_size must be greater than 0");
    }

    const auto n_test = (test_data != nullptr) ? test_data->size() : 0U;
    static std::mt19937_64 rng{std::random_device{}()};

    for (std::size_t epoch = 0; epoch < epochs; ++epoch)
    {
        std::shuffle(training_data.begin(), training_data.end(), rng);

        for (std::size_t k = 0; k < training_data.size(); k += mini_batch_size)
        {
            const auto batch_end = std::min(k + mini_batch_size, training_data.size());
            const std::vector<TrainingSample> mini_batch(training_data.begin() + static_cast<std::ptrdiff_t>(k),
                                                         training_data.begin() + static_cast<std::ptrdiff_t>(batch_end));
            update_mini_batch(mini_batch, eta);
        }

        if (test_data != nullptr)
        {
            std::cout << "Epoch " << epoch << ": " << evaluate(*test_data) << " / " << n_test << std::endl;
        }
        else
        {
            std::cout << "Epoch " << epoch << " complete" << std::endl;
        }
    }
}

void Network::update_mini_batch(const std::vector<TrainingSample>& mini_batch, const double eta)
{
    if (mini_batch.empty())
    {
        return;
    }

    std::vector<Vector> nabla_b;
    std::vector<Matrix> nabla_w;

    nabla_b.reserve(biases.size());
    nabla_w.reserve(weights.size());
    for (std::size_t i = 0; i < biases.size(); ++i)
    {
        nabla_b.push_back(zeros_vector(biases[i].size()));
        nabla_w.push_back(zeros_matrix(weights[i].size(), weights[i].empty() ? 0U : weights[i][0].size()));
    }

    for (const auto& [x, y] : mini_batch)
    {
        auto [delta_nabla_b, delta_nabla_w] = backprop(x, y);
        for (std::size_t i = 0; i < nabla_b.size(); ++i)
        {
            nabla_b[i] = vector_add(nabla_b[i], delta_nabla_b[i]);
            nabla_w[i] = matrix_add(nabla_w[i], delta_nabla_w[i]);
        }
    }

    const auto scale = eta / static_cast<double>(mini_batch.size());
    for (std::size_t i = 0; i < weights.size(); ++i)
    {
        weights[i] = matrix_sub(weights[i], matrix_scalar_mul(nabla_w[i], scale));
        biases[i] = vector_sub(biases[i], vector_scalar_mul(nabla_b[i], scale));
    }
}

std::pair<std::vector<Network::Vector>, std::vector<Network::Matrix>> Network::backprop(
    const Vector& x,
    const Vector& y) const
{
    std::vector<Vector> nabla_b;
    std::vector<Matrix> nabla_w;

    nabla_b.reserve(biases.size());
    nabla_w.reserve(weights.size());
    for (std::size_t i = 0; i < biases.size(); ++i)
    {
        nabla_b.push_back(zeros_vector(biases[i].size()));
        nabla_w.push_back(zeros_matrix(weights[i].size(), weights[i].empty() ? 0U : weights[i][0].size()));
    }

    Vector activation = x;
    std::vector<Vector> activations{ x };
    std::vector<Vector> zs;
    zs.reserve(biases.size());

    for (std::size_t i = 0; i < biases.size(); ++i)
    {
        Vector z = vector_add(matrix_vector_mul(weights[i], activation), biases[i]);
        zs.push_back(z);

        std::transform(z.begin(), z.end(), z.begin(), sigmoid);
        activation = z;
        activations.push_back(activation);
    }

    Vector delta = vector_mul(cost_derivative(activations.back(), y), [&] {
        Vector sig_prime = zs.back();
        std::transform(sig_prime.begin(), sig_prime.end(), sig_prime.begin(), sigmoid_prime);
        return sig_prime;
    }());

    nabla_b.back() = delta;
    nabla_w.back() = outer_product(delta, activations[activations.size() - 2]);

    for (std::size_t l = 2; l < num_layers; ++l)
    {
        const auto z_index = zs.size() - l;
        const auto w_index = weights.size() - l + 1;
        const auto nb_index = nabla_b.size() - l;
        const auto nw_index = nabla_w.size() - l;
        const auto activation_index = activations.size() - l - 1;

        Vector sp = zs[z_index];
        std::transform(sp.begin(), sp.end(), sp.begin(), sigmoid_prime);

        delta = vector_mul(matrix_vector_mul(transpose(weights[w_index]), delta), sp);
        nabla_b[nb_index] = delta;
        nabla_w[nw_index] = outer_product(delta, activations[activation_index]);
    }

    return { nabla_b, nabla_w };
}

std::size_t Network::evaluate(const std::vector<TestSample>& test_data) const
{
    std::size_t correct = 0;
    for (const auto& [x, y] : test_data)
    {
        const auto output = feedforward(x);
        if (argmax(output) == y)
        {
            ++correct;
        }
    }
    return correct;
}

Network::Vector Network::cost_derivative(const Vector& output_activations, const Vector& y)
{
    return vector_sub(output_activations, y);
}

double Network::sigmoid(const double z)
{
    return 1.0 / (1.0 + std::exp(-z));
}

double Network::sigmoid_prime(const double z)
{
    const auto sig = sigmoid(z);
    return sig * (1.0 - sig);
}

void test_neuronal_net_026()
{
    std::cout << "*** test start neuronal net 026 ***" << std::endl;

    Network net{{2U, 3U, 1U}};
    std::cout << "num_layers: " << net.num_layers << std::endl;
    std::cout << "biases: " << net.biases.size() << std::endl;
    std::cout << "weights: " << net.weights.size() << std::endl;

    const auto output = net.feedforward({0.05, 0.95});
    std::cout << "feedforward output size: " << output.size() << std::endl;

    std::vector<Network::TrainingSample> training_data{
        {{0.0, 0.0}, {1.0, 0.0}},
        {{0.0, 1.0}, {0.0, 1.0}},
        {{1.0, 0.0}, {0.0, 1.0}},
        {{1.0, 1.0}, {1.0, 0.0}},
    };

    std::vector<Network::TestSample> test_data{
        {{0.0, 0.0}, 0U},
        {{0.0, 1.0}, 1U},
        {{1.0, 0.0}, 1U},
        {{1.0, 1.0}, 0U},
    };

    net.SGD(training_data, 2U, 2U, 0.5, &test_data);

    std::cout << "*** test end neuronal net 026 ***" << std::endl;
}
