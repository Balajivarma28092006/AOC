
/*
  the buttons initially displays 0 
  [A] -> button pressed 
  [*A] -> multiply A with the existing value on the screen
  [/A] -> divides the value on the screen by A and round it off to the floor value 
  [A->B] -> replace all the displayed instances with B 
  [oct] -> replace the digits from binary to octal 
  [bksp] -> backspace 

  Atmost 3 buttons means if i have 6 buttons i can get 41 chances including duplicates
*/
import java.nio.file.*;
import java.util.*;

public class Main2 {
    static List<String> buttons = new ArrayList<>();
    static Set<Long> results = new HashSet<>();

    // the button that was pressed and the value that we have already on the screen
    static long apply(String button, long value) {
        if (button.equals("oct")) {
            String result = Long.toString(Long.parseLong(Long.toOctalString(value)));
            if (result.length() > 4)
                return value;
            return Long.parseLong(result);
        }
        if (button.equals("bksp")) {
            String result = Long.toString(value / 10);
            if (result.length() > 4)
                return value;
            return Long.parseLong(result);
        }

        if (button.startsWith("*")) {
            String result = Long.toString(value * Long.parseLong(button.substring(1)));
            if (result.length() > 4) {
                return value;
            }
            return Long.parseLong(result);
        }

        if (button.startsWith("/")) {
            String result = Long.toString(value / Long.parseLong(button.substring(1)));
            if (result.length() > 4)
                return value;
            return Long.parseLong(result);
        }
        if (button.contains("->")) {
            String[] parts = button.split("->");
            String upated = Long.toString(value).replace(parts[0], parts[1]);
            String result = Long.toString(Long.parseLong(upated));
            if (result.length() > 4)
                return value;
            return Long.parseLong(result);
        }
        // all digits operation
        long digit = Long.parseLong(button);
        if (value == 0) {
            return digit;
        }

        String result = Long.toString(value * 10 + digit);
        if (result.length() > 4) {
            return value;
        }
        return Long.parseLong(result);
    }

    // dfs function that checks branches to all others things until it reaches the
    // depth of 3
    static void dfs(long value) {
        // if the current number is new we need to explore all the other things
        if(!results.add(value)){
            return;
        }
        for (String button : buttons) {
            long newValue = apply(button, value);
            dfs(newValue);
        }
    }

    public static void main(String[] args) throws Exception {
        // never new that this was a dfs solution lol
        // so the depth is 3 and we need to generate all the possibilites

        String lines = Files.readString(Path.of("inputs.txt")).trim();
        for (String line : lines.split("\\s+")) {
            line = line.replace("[", "").replace("]", "");
            if (!line.isEmpty()) {
                buttons.add(line);
            }
        }
        IO.println(buttons);
        long sum = 0;
        dfs(0);
        for (long number : results) {
            sum += number;
        }
        System.out.println(sum);
    }
}
