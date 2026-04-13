FROM gcc:latest
WORKDIR /app
COPY . /app
RUN g++ -std=c++17 -pthread -c auditlog.cpp -o auditlog.o
CMD ["tail", "-f", "/dev/null"]
