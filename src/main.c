#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const int epochs_default = 10;
const double learning_rate_default = 0.01;
const int batch_size_default = 32;

void printUsage(const char* program_name) {
  printf("Usage: %s <mode> [options...]\n\n", program_name);
  printf("Modes:\n");
  printf("  train [--epochs N] [--lr RATE] [--batch-size N] [--save MODEL]\n");
  printf("  test --model MODEL\n");
  printf("  predict --model MODEL --image IMAGE\n\n");
  printf("Options:\n");
  printf("  --epochs      N Number of training epochs (default: %d)\n",
         epochs_default);
  printf("  --lr RATE     Learning rate (default: %.2f)\n",
         learning_rate_default);
  printf("  --batch-size  N Batch size for training (default: %d)\n",
         batch_size_default);
  printf("  --save Model  Save trained model to file\n");
  printf("  --model MODEL Load model from file\n");
  printf("  --image IMAGE Image file to predict\n");
}

typedef struct {
  int epochs;
  double learningRate;
  int batchSize;
  char* modelPath;
} TrainingArgs;

TrainingArgs parseTrainingArgs(int argc, char* argv[]) {
  TrainingArgs args;
  args.epochs = epochs_default;
  args.learningRate = learning_rate_default;
  args.batchSize = batch_size_default;
  args.modelPath = NULL;

  for (int i = 2; i < argc; i++) {
    if (strcmp(argv[i], "--epochs") == 0 && i + 1 < argc) {
      args.epochs = atoi(argv[i + 1]);
      if (args.epochs <= 0) {
        fprintf(stderr, "invalid value for --epochs: %s\n", argv[i + 1]);
        exit(1);
      }
      i++;
    } else if (strcmp(argv[i], "--lr") == 0 && i + 1 < argc) {
      args.learningRate = atof(argv[i + 1]);
      if (args.learningRate <= 0) {
        fprintf(stderr, "invalid value for --lr: %s\n", argv[i + 1]);
        exit(1);
      }
      i++;
    } else if (strcmp(argv[i], "--batch-size") == 0 && i + 1 < argc) {
      args.batchSize = atoi(argv[i + 1]);
      if (args.batchSize <= 0) {
        fprintf(stderr, "invalid value for --batch-size: %s\n", argv[i + 1]);
        exit(1);
      }
      i++;
    } else if (strcmp(argv[i], "--save") == 0 && i + 1 < argc) {
      args.modelPath = argv[i + 1];
      i++;
    } else {
      fprintf(stderr, "unknown flag: %s\n", argv[i]);
      exit(1);
    }
  }

  return args;
}

typedef struct {
  char* modelPath;
} TestingArgs;

TestingArgs parseTestingArgs(int argc, char* argv[]) {
  TestingArgs args;
  args.modelPath = NULL;

  for (int i = 2; i < argc; i++) {
    if (strcmp(argv[i], "--model") == 0 && i + 1 < argc) {
      args.modelPath = argv[i + 1];
      i++;
    } else {
      fprintf(stderr, "unknown flag: %s\n", argv[i]);
      exit(1);
    }
  }

  if (args.modelPath == NULL) {
    fprintf(stderr, "error: model path not included\n");
    printUsage(argv[0]);
    exit(1);
  }

  return args;
}

typedef struct {
  char* modelPath;
  char* imagePath;
} PredictionArgs;

PredictionArgs parsePredictionArgs(int argc, char* argv[]) {
  PredictionArgs args;
  args.modelPath = NULL;
  args.imagePath = NULL;

  for (int i = 2; i < argc; i++) {
    if (strcmp(argv[i], "--model") == 0 && i + 1 < argc) {
      args.modelPath = argv[i + 1];
      i++;
    } else if (strcmp(argv[i], "--image") == 0 && i + 1 < argc) {
      args.imagePath = argv[i + 1];
      i++;
    } else {
      fprintf(stderr, "unknown flag: %s\n", argv[i]);
      exit(1);
    }
  }

  if (args.modelPath == NULL) {
    fprintf(stderr, "error: model path not included\n");
    printUsage(argv[0]);
    exit(1);
  }

  if (args.imagePath == NULL) {
    fprintf(stderr, "error: image path not included\n");
    printUsage(argv[0]);
    exit(1);
  }

  return args;
}

int main(int argc, char* argv[]) {
  if (argc < 2) {
    printUsage(argv[0]);
    return 1;
  }

  char* command = argv[1];

  if (strcmp(command, "train") == 0) {
    printf("Training...\n");
    TrainingArgs args = parseTrainingArgs(argc, argv);
    printf("Epochs: %d, Learning rate: %.2f, Batch size: %d, Model path: %s\n",
           args.epochs, args.learningRate, args.batchSize, args.modelPath);
  } else if (strcmp(command, "test") == 0) {
    printf("Testing...\n");
    TestingArgs args = parseTestingArgs(argc, argv);
    printf("Model path: %s\n", args.modelPath);
  } else if (strcmp(command, "predict") == 0) {
    printf("Predicting...\n");
    PredictionArgs args = parsePredictionArgs(argc, argv);
    printf("Model path: %s, Image path: %s\n", args.modelPath, args.imagePath);
  } else {
    printUsage(argv[0]);
    return 1;
  }
  return 0;
}
