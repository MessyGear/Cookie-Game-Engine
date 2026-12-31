import subprocess

def start_http_server():
    
    print("\033[33m:: Starting Server on this PC ::")

    try:
        print("http://localhost:8000")
        subprocess.run(["python", "-m", "http.server"])

        print("\033[0m")

    except KeyboardInterrupt:
        print("\033[33m:: HTTP server stopped.Terminate Process ::\033[0m")

if __name__ == "__main__":
    start_http_server()