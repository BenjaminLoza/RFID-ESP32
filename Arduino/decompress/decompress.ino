const int lineLength = 97;

String rleDecompress(const String &input) {
  String output = "";
  int i = 0;

  while (i < input.length()) {
    char c = input[i++];

    String num = "";
    while (i < input.length() && isDigit(input[i])) {
      num += input[i++];
    }

    int count = num.toInt();
    for (int j = 0; j < count; j++) {
      output += c;
    }
  }
  return output;
}

void setup() {
  Serial.begin(115200);
String outputString = "";

  String compressed = "-327+18-75+2#4+4#1+15-68+1#11+1#1+18-62+2#13+20#1+1-59+1#16+8-6+2-2+6-54+1#12+4#1+8-16+2-52+1#11+7#2+6-18+1-50+1#9+7-1+5-73+1#8+5-82+1#8+3-85+1#5+5-85+1#4+6-86+1#3+7-86+1#4+7-85+1#5+5-86+1#5+6-85+2#5+5-86#8+3-86+1#7+3-86+1#7+2-15+8-6+4#1+4-50#6+2-9+6#9+1-4+1#6+4-49+1#6-8+4#3+11-5+5#3+1-52+1#10+1#1+3#6+2#1+7-4+4#4-9+2-36+1#2+4-1+1#2+1-4+5#2+2#2+1-3+2-1+3-4+1#1-55+8#2+1-6+1-4+2-10+2-4+1-57+5#2+1#1+1-7+1-14+2-64+5-2+2-21+1-67+3-98+1-94+1-4+1-20+1-75+1-19+1-76+2-16+1-3+1#3+3-66+4-22+2#4+1-67+2-23+5-66+4-10+1-83+4-9+1-1+17-3+2-60+5-9+9-75+5-20+3-70+5-17+6-71+8-91+8-78+1-12+9-74+1-15+9-72+1-16+20-79+14-45+9-35+7-43+9-88+8-48+1-40+5-50+1#1-40+2-52+1-42";  // aquí va lo que yo te genere
  String decompressed = rleDecompress(compressed);
 int count = 0;
  for (int i = 0; i < decompressed.length(); i++) {
    outputString += decompressed[i];
    count++;

    if (count == lineLength) {
      outputString += '\n';
      count = 0;
    }
  }

  Serial.println("=== Resultado formateado ===");
  Serial.println(outputString);
}

void loop() {}