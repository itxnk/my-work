FROM gcc:latest

WORKDIR /app

COPY nk.cpp .

RUN g++ -std=c++17 -O2 -Wall -Wextra nk.cpp -o nk

EXPOSE 8080

CMD ["./nk"]
