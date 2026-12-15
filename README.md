# NK C++ Website + Docker + Kubernetes

A small C++ web server that displays an NK welcome page on port **8080**.

## 1. Run with Docker

Build the image:

```bash
docker build -t nk:latest .
```

Run it:

```bash
docker run --rm -p 8080:8080 --name nk-website nk:latest
```

Open http://localhost:8080 in your browser.

## 2. Run on Minikube

Build the image on your computer:

```bash
docker build -t nk:latest .
```

Copy the image into Minikube:

```bash
minikube image load nk:latest
```

Deploy the Kubernetes files:

```bash
kubectl apply -f k8s/
kubectl get pods
kubectl get services
```

Open the website:

```bash
minikube service nk-service --url
```

If that command prints a URL, open it in your browser. Keep that command's terminal open if it creates a tunnel. On a setup where the Minikube IP is directly reachable, you can also use:

```
http://$(minikube ip):30080
```

## 3. Simple CI

GitHub Actions runs when code is pushed or a pull request is opened/updated:

1. Downloads the repository code.
2. Compiles `nk.cpp`.
3. Starts the web server.
4. Sends an HTTP request with `curl`.
5. Checks that the page contains **Hello! This is NK.**

A green CI check means the C++ website compiled and returned the expected page. This workflow tests the application; it does not publish a Docker image.
