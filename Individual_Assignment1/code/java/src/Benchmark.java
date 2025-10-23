import java.io.FileWriter;
import java.io.IOException;
import java.util.Random;

public class Benchmark {
    public static double[][] createMatrix(int n) {
        double[][] mat = new double[n][n];
        Random rand = new Random();
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                mat[i][j] = rand.nextDouble();
        return mat;
    }

    public static double[][] multiplyMatrices(double[][] A, double[][] B) {
        int n = A.length;
        double[][] C = new double[n][n];
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                for (int k = 0; k < n; k++)
                    C[i][j] += A[i][k] * B[k][j];
        return C;
    }

    public static void main(String[] args) {
        int[] sizes = {256, 512, 1024};
        String filePath = "C:/Users/lucia/Individual_Assignment1/results/java_times.csv";

        try (FileWriter csvWriter = new FileWriter(filePath)) {
            csvWriter.write("size,run,time_seconds\n");

            for (int n : sizes) {
                for (int run = 1; run <= 3; run++) {
                    double[][] A = createMatrix(n);
                    double[][] B = createMatrix(n);

                    long start = System.nanoTime();
                    double[][] C = multiplyMatrices(A, B);
                    long end = System.nanoTime();

                    double timeSeconds = (end - start) / 1e9;
                    csvWriter.write(n + "," + run + "," + timeSeconds + "\n");
                    System.out.printf("Java - n=%d run=%d time=%.4fs%n", n, run, timeSeconds);
                }
            }

            System.out.println("✅ Benchmark Java is finished. Results are kept in results/java_times.csv");

        } catch (IOException e) {
            e.printStackTrace();
        }
    }
}


