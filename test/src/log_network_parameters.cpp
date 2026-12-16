#include <filesystem>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <system_error>

#include <log_network_parameters.h>

void log_network_parameters(const Network& network)
{
	std::error_code filesystem_error;
	std::filesystem::create_directories("logs", filesystem_error);
	if (filesystem_error)
	{
		throw std::runtime_error("Failed to create logs directory: " + filesystem_error.message());
	}

	std::ofstream log_file("logs/network.log", std::ios::app);
	if (!log_file)
	{
		throw std::runtime_error("Failed to open logs/network.log for writing");
	}

	log_file << std::setprecision(10) << "Network initialized\nLayer sizes: ";
	for (std::size_t i = 0; i < network.sizes.size(); ++i)
	{
		if (i != 0)
		{
			log_file << ", ";
		}
		log_file << network.sizes[i];
	}

	log_file << "\nBiases:\n";
	for (std::size_t layer = 0; layer < network.biases.size(); ++layer)
	{
		log_file << "  Layer " << (layer + 1U) << ": [";
		for (std::size_t i = 0; i < network.biases[layer].size(); ++i)
		{
			if (i != 0)
			{
				log_file << ", ";
			}
			log_file << network.biases[layer][i];
		}
		log_file << "]\n";
	}

	log_file << "Weights:\n";
	for (std::size_t layer = 0; layer < network.weights.size(); ++layer)
	{
		log_file << "  Layer " << (layer + 1U) << ":\n";
		for (const auto& row : network.weights[layer])
		{
			log_file << "    [";
			for (std::size_t i = 0; i < row.size(); ++i)
			{
				if (i != 0)
				{
					log_file << ", ";
				}
				log_file << row[i];
			}
			log_file << "]\n";
		}
	}
	log_file << "----------------------------------------\n";
	log_file.close();
	if (!log_file)
	{
		throw std::runtime_error("Failed to write logs/network.log");
	}
}
