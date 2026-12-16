#pragma once

#include <cstddef>
#include <utility>
#include <vector>

class Network
{
public:
	using Vector = std::vector<double>;
	using Matrix = std::vector<std::vector<double>>;

	struct TrainingSample
	{
		Vector x;
		Vector y;
	};

	struct TestSample
	{
		Vector x;
		std::size_t y{};
	};

	explicit Network(const std::vector<std::size_t>& sizes);

	Vector feedforward(Vector a) const;
	void SGD(
		std::vector<TrainingSample>& training_data,
		std::size_t epochs,
		std::size_t mini_batch_size,
		double eta,
		const std::vector<TestSample>* test_data = nullptr);
	void update_mini_batch(const std::vector<TrainingSample>& mini_batch, double eta);
	std::pair<std::vector<Vector>, std::vector<Matrix>> backprop(const Vector& x, const Vector& y) const;
	std::size_t evaluate(const std::vector<TestSample>& test_data) const;

	static Vector cost_derivative(const Vector& output_activations, const Vector& y);
	static double sigmoid(double z);
	static double sigmoid_prime(double z);

	std::size_t num_layers{};
	std::vector<std::size_t> sizes;
	std::vector<Vector> biases;
	std::vector<Matrix> weights;
};

void test_neuronal_net_026();

