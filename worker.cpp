#include <mpi.h>
#include <iostream>

int main(int argc, char **argv) {
	std::cout << "Worker " <<" lanched" << std::endl;
    MPI_Init(&argc, &argv);

    int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
	std::cout << "Worker " << world_rank << " alive" << std::endl;

    const int MASTER_RANK = 0;

    if (world_rank != MASTER_RANK) {
        int value;
        MPI_Status status;

        MPI_Recv(&value, 1, MPI_INT, MASTER_RANK, 0, MPI_COMM_WORLD, &status);

        int result = value * value;
        std::cout << "Worker " << world_rank << " computed " << result << std::endl;

        MPI_Send(&result, 1, MPI_INT, MASTER_RANK, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
