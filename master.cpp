// master.cpp
#include <mpi.h>
#include <iostream>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int world_size;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);

    const int MASTER_RANK = 0;

    // Define tasks: compute square of numbers 1..5
    std::vector<int> tasks = {1, 2, 3, 4, 5};

    if (world_rank == MASTER_RANK) {
        // -------------------
        // Master code
        // -------------------
        std::cout << "Master starting with " << world_size - 1 << " workers." << std::endl;

        // Send tasks to workers in round-robin
        for (size_t i = 0; i < tasks.size(); ++i) {
            int worker_rank = (i % (world_size - 1)) + 1; // ranks 1..N
            int value = tasks[i];
            MPI_Send(&value, 1, MPI_INT, worker_rank, 0, MPI_COMM_WORLD);
            std::cout << "Sent value " << value << " to worker " << worker_rank << std::endl;
        }

        // Receive results from workers
        for (size_t i = 0; i < tasks.size(); ++i) {
            int worker_rank = (i % (world_size - 1)) + 1;
            int result;
            MPI_Recv(&result, 1, MPI_INT, worker_rank, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            std::cout << "Received result " << result << " from worker " << worker_rank << std::endl;
        }

        std::cout << "All tasks completed!" << std::endl;

    } else {
        // -------------------
        // Worker code
        // -------------------
        for (size_t i = world_rank - 1; i < tasks.size(); i += (world_size - 1)) {
            int value;

            // Receive task from master
            MPI_Recv(&value, 1, MPI_INT, MASTER_RANK, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            // Compute result
            int result = value * value;

            // Send back to master
            MPI_Send(&result, 1, MPI_INT, MASTER_RANK, 0, MPI_COMM_WORLD);
        }
    }

    MPI_Finalize();
    return 0;
}
