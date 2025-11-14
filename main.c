#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// FILE *input_file;
// FILE *output_file;

typedef struct {
  int size;
  int priority;
  uint8_t *bytes;
} Package;

int left(int i) { return 2 * i + 1; }

int right(int i) { return 2 * i + 2; }

void heapify(Package *vector, int size, int dad) {
  int newDad = dad;
  int l = left(dad);
  int r = right(dad);

  if (l < size && vector[l].priority > vector[newDad].priority) {
    newDad = l;
  }

  if (r < size && vector[r].priority > vector[newDad].priority) {
    newDad = r;
  }

  if (newDad != dad) {
    Package swap = vector[dad];
    vector[dad] = vector[newDad];
    vector[newDad] = swap;

    heapify(vector, size, newDad);
  }
}

void build_heap(Package *vector, int size) {
  for (int i = (size / 2) - 1; i >= 0; i--) {
    heapify(vector, size, i);
  }
}

void heapSort(Package *vector, int size) {
  Package swap;

  build_heap(vector, size);

  for (int i = size - 1; i > 0; i--) {
    swap = vector[0];
    vector[0] = vector[i];
    vector[i] = swap;

    heapify(vector, i, 0);
  }
}

void initSizes(FILE *input_file, int *packages, int *sizeMem) {
  fscanf(input_file, "%d", packages);
  fscanf(input_file, "%d", sizeMem);
}

void printPackge(Package *package) {
  printf("priority: %d, ", package->priority);
  printf("size: %d, bytes: ", package->size);
  for (int i = 0; i < package->size; i++) {
    printf("%02X ", package->bytes[i]);
  }
  printf("\n");
}

void printPackges(Package *packages, int num_packages) {
  for (int i = 0; i < num_packages; i++) {
    printPackge(&packages[i]);
  }
}

void loadData(FILE *input_file, Package *packages, int num_packages) {
  for (int i = 0; i < num_packages; i++) {
    fscanf(input_file, "%d", &packages[i].priority);
    fscanf(input_file, "%d", &packages[i].size);
    packages[i].bytes = calloc(packages[i].size, sizeof(uint8_t));
    for (int j = 0; j < packages[i].size; j++) {
      fscanf(input_file, "%hhx", &packages[i].bytes[j]);
    }
  }
}

void writePackage(FILE *output_file, Package *package) {
  for (int i = 0; i < package->size; i++) {
    fprintf(output_file, "%02X", package->bytes[i]);
    if (i + 1 < package->size) {
      fprintf(output_file, ",");
    }
  }
  fprintf(output_file, "|");
}
void writePackages(FILE *output_file, Package *packages, int packageCounter) {
  for (int i = packageCounter - 1; i >= 0; i--) {
    writePackage(output_file, &packages[i]);
  }
}

void router(char *inputFilePath, char *outputFilePath) {
  FILE *input_file = fopen(inputFilePath, "r");
  FILE *output_file = fopen(outputFilePath, "w+");

  if (!input_file) {
    printf("Falha na leitura do arquivo");
    return;
  }
  if (!output_file) {
    printf("Falha na escrita do arquivo");
    return;
  }

  int num_packages = 0;
  int sizeMem = 0;
  initSizes(input_file, &num_packages, &sizeMem);
  // printf("numero de pacotes: %d\nRouter Size %d\n", num_packages, sizeMem);

  Package *packages = calloc(num_packages, sizeof(Package));
  Package *transmitPackeges = calloc(num_packages, sizeof(Package));
  loadData(input_file, packages, num_packages);
  // printPackges(packages, num_packages);

  int packageCounter = 0;
  int capacityCounter = 0;
  for (int i = 0; i < num_packages; i++) {
    if ((capacityCounter + packages[i].size) <= sizeMem) {
      transmitPackeges[packageCounter] = packages[i];
      packageCounter++;
      capacityCounter += packages[i].size;
    } else {
      heapSort(transmitPackeges, packageCounter);
      fprintf(output_file, "|");
      writePackages(output_file, transmitPackeges, packageCounter);
      fprintf(output_file, "\n");
      packageCounter = 0;
      capacityCounter = 0;
      transmitPackeges[packageCounter] = packages[i];
      packageCounter++;
      capacityCounter += packages[i].size;
    }
  }
  if (packageCounter > 0) {
    heapSort(transmitPackeges, packageCounter);
    fprintf(output_file, "|");
    writePackages(output_file, transmitPackeges, packageCounter);
    fprintf(output_file, "\n");
    packageCounter = 0;
    capacityCounter = 0;
  }
  // fclose(input_file);
  // fclose(output_file);
}

int main(int argc, char *argv[]) {
  router(argv[1], argv[2]);

  return 0;
}
