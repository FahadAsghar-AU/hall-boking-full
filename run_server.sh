#!/usr/bin/env bash
set -e

cd "$(dirname "$0")/Project1"

echo "Building Hall Booking System..."
clang++ -std=c++17 -pthread main.cpp src/*.cpp -o hall_booking

echo "Starting server on http://localhost:8080..."
./hall_booking
