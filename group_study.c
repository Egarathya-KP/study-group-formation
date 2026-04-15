#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int K;
float *weights;

char subjectNames[50][50];
char interestNames[50][50];

// Result structure
struct Result {
    int id;
    float dist;
    float sim;
};

// Weighted distance
float distance(float a[], float b[]) {
    float sum = 0;

    for(int i = 0; i < K; i++) {
        float diff = a[i] - b[i];
        sum += weights[i] * diff * diff;
    }

    return sqrt(sum);
}

// Convert distance to similarity
float similarityScore(float dist) {
    return 1.0 / (1.0 + dist);
}

// Sorting function
int compare(const void *a, const void *b) {
    struct Result *r1 = (struct Result*)a;
    struct Result *r2 = (struct Result*)b;

    if (r1->dist < r2->dist) return -1;
    else if (r1->dist > r2->dist) return 1;
    return 0;
}

int main() {
    int n, subjects, interests;

    printf("Enter number of students: ");
    scanf("%d", &n);

    printf("Enter number of subjects: ");
    scanf("%d", &subjects);

    printf("Enter number of interests: ");
    scanf("%d", &interests);

    K = subjects + interests;

    weights = (float*)malloc(K * sizeof(float));

    // Input subject names + weights
    printf("\nEnter subject names and weights:\n");
    for(int i = 0; i < subjects; i++) {
        printf("Subject %d name: ", i+1);
        scanf("%s", subjectNames[i]);

        printf("Weight: ");
        scanf("%f", &weights[i]);
    }

    // Input interest names + weights
    printf("\nEnter interest names and weights:\n");
    for(int i = 0; i < interests; i++) {
        printf("Interest %d name: ", i+1);
        scanf("%s", interestNames[i]);

        printf("Weight: ");
        scanf("%f", &weights[subjects + i]);
    }

    // Store all students
    float **allPoints = (float**)malloc(n * sizeof(float*));
    int *ids = (int*)malloc(n * sizeof(int));

    // Input student data
    for(int i = 0; i < n; i++) {
        int id;
        printf("\nStudent ID: ");
        scanf("%d", &id);

        float *point = (float*)malloc(K * sizeof(float));

        printf("Enter marks:\n");
        for(int j = 0; j < subjects; j++) {
            printf("%s: ", subjectNames[j]);
            scanf("%f", &point[j]);
        }

        printf("Enter interests (0/1):\n");
        for(int j = 0; j < interests; j++) {
            printf("%s: ", interestNames[j]);
            scanf("%f", &point[subjects + j]);
        }

        allPoints[i] = point;
        ids[i] = id;
    }

    // Target student
    float *target = (float*)malloc(K * sizeof(float));

    printf("\nEnter target student data:\n");

    printf("Enter marks:\n");
    for(int i = 0; i < subjects; i++) {
        printf("%s: ", subjectNames[i]);
        scanf("%f", &target[i]);
    }

    printf("Enter interests:\n");
    for(int i = 0; i < interests; i++) {
        printf("%s: ", interestNames[i]);
        scanf("%f", &target[subjects + i]);
    }

    // Compute similarity
    struct Result results[n];

    for(int i = 0; i < n; i++) {
        results[i].id = ids[i];
        results[i].dist = distance(allPoints[i], target);
        results[i].sim = similarityScore(results[i].dist);
    }

    // Sort results
    qsort(results, n, sizeof(struct Result), compare);

    // Print ranking
    printf("\nStudents ranked by similarity:\n");

    for(int i = 0; i < n; i++) {
        printf("%d. Student %d -> Distance: %.3f | Similarity: %.3f\n",
               i+1, results[i].id, results[i].dist, results[i].sim);
    }

    // Select group
    int k;
    printf("\nEnter group size: ");
    scanf("%d", &k);

    printf("\nSelected Study Group:\n");
    for(int i = 0; i < k && i < n; i++) {
        printf("Student %d\n", results[i].id);
    }

    return 0;
}
