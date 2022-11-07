#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

int page_hits;
int page_misses;

void binary_representation(u_int8_t number){
    int digits[8];
    for (int i = 7; i >= 0; i--){
        digits[i] = number % 2;
        number /= 2;
    }

    for (int i = 0; i < 8; i++){
        printf("%d", digits[i]);
    }
    printf("\n");
}

struct RAM
{
    int number_of_cells;
    int* memory_cells;

    int* counters;
};

struct RAM* initialize_RAM(struct RAM* physical_memory, int number_of_cells) {
    physical_memory->number_of_cells = number_of_cells;
    physical_memory->memory_cells = (int*)malloc(physical_memory->number_of_cells * sizeof(int));
    physical_memory->counters = (int*)malloc(physical_memory->number_of_cells * sizeof(int));

    for (int cell_index = 0; cell_index < physical_memory->number_of_cells; cell_index++){
        physical_memory->memory_cells[cell_index] = -1; // setting up the default empty value
        physical_memory->counters[cell_index] = 0;
    }
}

void flush_RAM(struct RAM* physical_memory) {
    free(physical_memory->memory_cells);
}

void render_RAM_content(struct RAM* physical_memory) {
    for (int cell_index = 0; cell_index < physical_memory->number_of_cells; cell_index++){
        printf("%d ", physical_memory->memory_cells[cell_index]);
    }
    printf("\n");


    for (int cell_index = 0; cell_index < physical_memory->number_of_cells; cell_index++){
        binary_representation(physical_memory->counters[cell_index]);
    }
    printf("\n");
}

int page_position(struct RAM* physical_memory, int cell) {
    for (int cell_index = 0; cell_index < physical_memory->number_of_cells; cell_index++){
        if (physical_memory->memory_cells[cell_index] == cell){
            return cell_index;
        }
    }

    return -1;
}

void shift_counter(struct RAM* physical_memory) {
    for (int cell_index = 0; cell_index < physical_memory->number_of_cells; cell_index++){
        physical_memory->counters[cell_index] /= 2;
    }
}

void add_to_RAM(struct RAM* physical_memory, int cell) {
    shift_counter(physical_memory);

    int page_index = page_position(physical_memory, cell);

    if (page_index != -1){
        physical_memory->counters[page_index] += 256;
        page_hits++;
    }
    else{
        page_misses++;

        // Checking for page frame that is not still mirrored to something
        for (int cell_index = 0; cell_index < physical_memory->number_of_cells; cell_index++){
            if (physical_memory->memory_cells[cell_index] == -1){
                physical_memory->memory_cells[cell_index] = cell;
                physical_memory->counters[cell_index] = 256;

                return;
            }
        }

        // Checking for page frame that is to be removed since it was not referenced for a while
        int minimal = 256;
        int minimal_index = 0;
        for (int cell_index = 0; cell_index < physical_memory->number_of_cells; cell_index++){
            if (physical_memory->counters[cell_index] < minimal){
                minimal = physical_memory->counters[cell_index];
                minimal_index = cell_index;
            }
        }
        physical_memory->memory_cells[minimal_index] = cell;
        physical_memory->counters[minimal_index] = 256;
    }
}

void fetch_data(char filename[256], int* numbers_ptr, int* number_of_elements){
    FILE* file = fopen(filename, "r");

    char data[4096];
    fgets(data, 4096, file);
    char* token;
    token = strtok(data, " ");

    while( token != NULL ) {
        *(numbers_ptr+(*number_of_elements)) = atoi(token);
        token = strtok(NULL, " ");

        (*number_of_elements)++;
    }
    
    free(token);
    fclose(file);
}

int main(int argc, char** argv){
    int n = atoi(argv[1]);
    char input_file[256];
    strcpy(input_file, argv[2]);
    
    int added = 0;
    int numbers[4096];

    fetch_data(input_file, numbers, &added);

    page_hits = 0;
    page_misses = 0;

    struct RAM physical_memory;
    initialize_RAM(&physical_memory, n);
    
    for (int i = 0; i < added; i++){
        add_to_RAM(&physical_memory, numbers[i]);
    }

    flush_RAM(&physical_memory);

    double ratio = (double)page_hits / (double)page_misses;
    printf("n = %d\nHits: %d\nMiss: %d\nHit/Miss ratio: %f\n\n", n, page_hits, page_misses, ratio);
}
