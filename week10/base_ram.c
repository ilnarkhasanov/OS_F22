//#include <stdio.h>
//#include <stdlib.h>
//
//struct RAM
//{
//    int number_of_cells;
//    int* memory_cells;
//};
//
//struct RAM* initialize_RAM(struct RAM* physical_memory, int number_of_cells){
//    physical_memory->number_of_cells = number_of_cells;
//    physical_memory->memory_cells = (int*)malloc(physical_memory->number_of_cells * sizeof(int));
//
//    for (int cell_index = 0; cell_index < physical_memory->number_of_cells; cell_index++){
//        physical_memory->memory_cells[cell_index] = -1; // setting up the default empty value
//    }
//}
//
//void flush_RAM(struct RAM* physical_memory){
//    free(physical_memory->memory_cells);
//}
//
//void render_RAM_content(struct RAM* physical_memory){
//    for (int cell_index = 0; cell_index < physical_memory->number_of_cells; cell_index++){
//        printf("%d ", physical_memory->memory_cells[cell_index]);
//    }
//    printf("\n");
//}
//
//int main(){
//    struct RAM physical_memory;
//    initialize_RAM(&physical_memory, 3);
//
//    render_RAM_content(&physical_memory);
//
//    flush_RAM(&physical_memory);
//}
