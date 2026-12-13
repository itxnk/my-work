FROM gcc:latest

WORKDIR /app

COPY nk.cpp .

RUN g++ nk.cpp -o nk

CMD ["tail", "-f", "/dev/null"]
