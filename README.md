# NK Data Manager Website

A responsive data-entry website built with **HTML, CSS and JavaScript**. It lets you add, view, search, edit and delete records in a table, and export records to CSV.

## Features

- Add records with name, email, department and status.
- View records in a table.
- Search records.
- Edit and delete records.
- Export all records to a CSV file.
- Save records in the browser using localStorage.

> **Storage note:** This version is frontend-only. Records are saved in the current browser on the current device. They are not sent to a backend or database and will not automatically appear on another device.

## 1. Open locally

Open `index.html` in your browser, or start a simple local web server:

```bash
python3 -m http.server 8000
```

Then visit http://localhost:8000.

## 2. Run with Docker

Build the Nginx image:

```bash
docker build -t nk:latest .
```

Run it:

```bash
docker run --rm -d --name nk-website -p 8080:80 nk:latest
```

Open http://localhost:8080.

Stop the container:

```bash
docker stop nk-website
```

## 3. Run on Minikube

Build and load the image:

```bash
docker build -t nk:latest .
minikube image load nk:latest
```

Apply the Kubernetes manifests:

```bash
kubectl apply -f k8s/
kubectl rollout status deployment/nk-app
kubectl get pods,services
```

Open the service:

```bash
minikube service nk-service --url
```

Keep the terminal open if Minikube creates a tunnel.

## 4. CI

GitHub Actions checks that the website contains its expected UI elements and builds the Docker image. It does not publish the image to a container registry.
