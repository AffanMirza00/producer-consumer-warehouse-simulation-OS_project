#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

// Colors
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define BLUE "\033[1;34m"
#define RESET "\033[0m"

// Configuration
#define MAX_ITEMS 20

// Dynamic Buffer
int *buffer;
int BUFFER_SIZE;

// Circular Queue Variables
int in = 0;
int out = 0;

// Statistics
int producedCount = 0;
int consumedCount = 0;

// Synchronization
sem_t empty;
sem_t full;
pthread_mutex_t mutex;

// Log File
FILE *logFile;

// Loading Animation
void loadingAnimation()
{
    printf(BLUE "\nStarting Warehouse Simulation");
    fflush(stdout);

    for(int i = 0; i < 5; i++)
    {
        printf(".");
        fflush(stdout);
        sleep(1);
    }

    printf(GREEN "\nSystem Ready!\n\n" RESET);
}

// Logging Function
void writeLog(char message[])
{
    fprintf(logFile, "%s\n", message);
    fflush(logFile);
}

// Display Buffer
void displayBuffer()
{
    printf(YELLOW "\nWarehouse Buffer: [ ");

    for(int i = 0; i < BUFFER_SIZE; i++)
    {
        if(buffer[i] == -1)
            printf("_ ");
        else
            printf("%d ", buffer[i]);
    }

    printf("]\n\n" RESET);
}

// Producer Thread
void *producer(void *arg)
{
    int id = *(int *)arg;
    char logMessage[200];

    while(1)
    {
        int item = rand() % 100;

        sem_wait(&empty);

        pthread_mutex_lock(&mutex);

        if(producedCount >= MAX_ITEMS)
        {
            pthread_mutex_unlock(&mutex);
            sem_post(&empty);
            pthread_exit(NULL);
        }

        buffer[in] = item;

        printf(GREEN
               "Producer %d produced item %d at position %d\n",
               id, item, in);

        sprintf(logMessage,
                "Producer %d produced item %d at position %d",
                id, item, in);

        writeLog(logMessage);

        in = (in + 1) % BUFFER_SIZE;

        producedCount++;

        displayBuffer();

        pthread_mutex_unlock(&mutex);

        sem_post(&full);

        sleep(rand() % 3 + 1);
    }
}

// Consumer Thread
void *consumer(void *arg)
{
    int id = *(int *)arg;
    char logMessage[200];

    while(1)
    {
        sem_wait(&full);

        pthread_mutex_lock(&mutex);

        if(consumedCount >= MAX_ITEMS)
        {
            pthread_mutex_unlock(&mutex);
            sem_post(&full);
            pthread_exit(NULL);
        }

        int item = buffer[out];

        buffer[out] = -1;

        printf(RED
               "Consumer %d consumed item %d from position %d\n",
               id, item, out);

        sprintf(logMessage,
                "Consumer %d consumed item %d from position %d",
                id, item, out);

        writeLog(logMessage);

        out = (out + 1) % BUFFER_SIZE;

        consumedCount++;

        displayBuffer();

        pthread_mutex_unlock(&mutex);

        sem_post(&empty);

        sleep(rand() % 4 + 1);

        if(consumedCount >= MAX_ITEMS)
            pthread_exit(NULL);
    }
}

int main()
{
    int producers;
    int consumers;

    srand(time(NULL));

    // Open Log File
    logFile = fopen("warehouse_log.txt", "w");

    if(logFile == NULL)
    {
        printf("Error creating log file.\n");
        return 1;
    }

    loadingAnimation();

    printf(BLUE
           "===== PRODUCER CONSUMER WAREHOUSE SIMULATION =====\n"
           RESET);

    printf("Enter Number of Producers: ");
    scanf("%d", &producers);

    printf("Enter Number of Consumers: ");
    scanf("%d", &consumers);

    printf("Enter Warehouse Capacity: ");
    scanf("%d", &BUFFER_SIZE);

    // Dynamic Memory Allocation
    buffer = (int *)malloc(BUFFER_SIZE * sizeof(int));

    if(buffer == NULL)
    {
        printf("Memory Allocation Failed!\n");
        return 1;
    }

    // Initialize Buffer
    for(int i = 0; i < BUFFER_SIZE; i++)
    {
        buffer[i] = -1;
    }

    pthread_t producerThreads[producers];
    pthread_t consumerThreads[consumers];

    int producerIDs[producers];
    int consumerIDs[consumers];

    // Initialize Synchronization
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);

    pthread_mutex_init(&mutex, NULL);

    // Create Producer Threads
    for(int i = 0; i < producers; i++)
    {
        producerIDs[i] = i + 1;

        pthread_create(
            &producerThreads[i],
            NULL,
            producer,
            &producerIDs[i]
        );
    }

    // Create Consumer Threads
    for(int i = 0; i < consumers; i++)
    {
        consumerIDs[i] = i + 1;

        pthread_create(
            &consumerThreads[i],
            NULL,
            consumer,
            &consumerIDs[i]
        );
    }

    // Wait for Producers
    for(int i = 0; i < producers; i++)
    {
        pthread_join(producerThreads[i], NULL);
    }

    // Wait for Consumers
    for(int i = 0; i < consumers; i++)
    {
        pthread_join(consumerThreads[i], NULL);
    }

    // Save Statistics
    fprintf(logFile,
            "\n\nTotal Produced Items: %d",
            producedCount);

    fprintf(logFile,
            "\nTotal Consumed Items: %d\n",
            consumedCount);

    fclose(logFile);

    // Cleanup
    pthread_mutex_destroy(&mutex);

    sem_destroy(&empty);
    sem_destroy(&full);

    free(buffer);

    printf(BLUE
           "\n===== SIMULATION FINISHED =====\n"
           RESET);

    printf(GREEN
           "Total Produced Items: %d\n",
           producedCount);

    printf(RED
           "Total Consumed Items: %d\n",
           consumedCount);

    printf(YELLOW
           "\nLog File Saved: warehouse_log.txt\n"
           RESET);

    return 0;
}
