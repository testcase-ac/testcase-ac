import java.util.*;
import java.io.*;

public class Main {

    public static void main(String[] args) throws IOException {
        
        BufferedReader reader = new BufferedReader(new InputStreamReader(System.in));

        
        int n = Integer.parseInt(reader.readLine());        
        int[] min_speed = new int[n];        
        String[] input = reader.readLine().split(" ");        
        for (int i=0; i<n; i++){
            min_speed[i] = Integer.parseInt(input[i]);
        }
        
        long start_speed = 0;
        boolean flag = false;
        int prev = -1;
        
        for (int i=n-1; i>=0; i--){
            if (!flag){
                if (prev > min_speed[i]){
                    flag = true;
                } else {
                    start_speed = min_speed[i];
                    prev = min_speed[i];
                }
            }
            if (flag){
                if (start_speed % min_speed[i] == 0){
                    
                } else {
                    double a = (double)start_speed;
                    double b = (double)min_speed[i];
                    long factor = (long)(a/b)+1;
                    start_speed = factor * min_speed[i];
                }
            }
        }
        
        BufferedWriter log = new BufferedWriter(new OutputStreamWriter(System.out));

        log.write(Long.toString(start_speed));
        log.flush();
        
        
    }
    
}
