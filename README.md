# NK Data Manager Website

A responsive, frontend-only data-entry website built with HTML, CSS and JavaScript. It lets you add, view, search, edit and delete records in a table, and export records to CSV.

## Features

- Add records with name, email, department and status.
- View, search, edit and delete records.
- Export records to CSV.
- Save records in the current browser using localStorage.

> **Storage note:** This version has no backend or database. Records stay in the current browser on the current device.

## Branch workflow

Use `develop` as the integration branch. Feature branches must be merged into `develop` first. After changes are reviewed and tested on `develop`, open a separate pull request from `develop` into `main`.

```text
feature/<name>  ->  develop  ->  main
```

## 1. Run locally

Open `index.html` in your browser, or run:

```bash
python3 -m http.server 8000
```

Visit http://localhost:8000.

## 2. Run with Docker

```bash
docker build -t nk:latest .
docker run --rm -d --name nk-website -p 8081:80 nk:latest
```

Visit http://localhost:8081. Stop it with `docker stop nk-website`.

## 3. Run with plain Kubernetes manifests

Build the image and make it available inside Minikube:

```bash
docker build -t nk:latest .
minikube image load nk:latest
kubectl apply -f k8s/
kubectl rollout status deployment/nk-app
kubectl get pods,services
```

The Service is a NodePort on 30080. Open it with:

```bash
minikube service nk-service --url
```

## 4. Run with Helm

The Helm chart in `helm/nk-app` packages the same Deployment and Service. It is an alternative to applying the raw `k8s/` YAML files; do not install both versions at the same time because they manage similar workloads.

```bash
minikube image load nk:latest
helm lint ./helm/nk-app
helm template nk-app ./helm/nk-app
helm upgrade --install nk-app ./helm/nk-app \
  --namespace nk-app --create-namespace
kubectl get pods,services -n nk-app
minikube service nk-app -n nk-app --url
```

Change settings such as replicas, image tag or service type in `helm/nk-app/values.yaml`, or override them with `--set`.

Remove the Helm release:

```bash
helm uninstall nk-app -n nk-app
```

## 5. Deploy with Argo CD (GitOps)

Argo CD watches the Git repository and keeps the Kubernetes application aligned with the Helm chart in Git. The Application definition is in `argocd/application.yaml`; it tracks the `develop` branch and reads the chart at `helm/nk-app`.

First, start Minikube and make the local image available:

```bash
minikube start
minikube image load nk:latest
```

Install Argo CD in the cluster:

```bash
kubectl create namespace argocd
kubectl apply -n argocd --server-side=true -f https://raw.githubusercontent.com/argoproj/argo-cd/stable/manifests/install.yaml
kubectl wait --for=condition=Available deployment --all -n argocd --timeout=300s
```

Once the Argo CD configuration is present on the `develop` branch, register the application:

```bash
kubectl apply -f argocd/application.yaml
kubectl get applications -n argocd
kubectl get pods,services -n nk-app
```

Open the Argo CD UI in another terminal:

```bash
kubectl port-forward svc/argocd-server -n argocd 8082:443
```

Visit https://localhost:8082 and accept the local self-signed certificate warning. Get the initial admin password with:

```bash
argocd admin initial-password -n argocd
```

If the Argo CD CLI is not installed, retrieve it directly with:

```bash
kubectl -n argocd get secret argocd-initial-admin-secret \
  -o jsonpath="{.data.password}" | base64 -d; echo
```

The initial username is `admin`. Change the password after the first login.

### How the GitOps flow works

1. Merge a feature branch into `develop` after review.
2. Argo CD detects the updated `develop` branch.
3. Argo CD renders the Helm chart and compares it with the live cluster.
4. Automated sync applies the desired state; pruning removes resources deleted from Git, and self-heal corrects manual drift.
5. After testing on `develop`, promote the tested changes to `main` with a separate pull request.

> **Local image note:** The chart defaults to `nk:latest` with `IfNotPresent`, suitable for the local Minikube image loaded above. For a different Kubernetes cluster, publish the image to a container registry and set `image.repository` and `image.tag` in the Helm values. A cluster outside your laptop cannot use an image that exists only in your local Minikube/Docker image store.

## 6. Create a multi-node Minikube cluster with Terraform

Terraform creates a separate Minikube profile named `my-work-tf` with two Kubernetes nodes. Your existing default Minikube cluster is not changed.

From the repository root:

```bash
cd infra/terraform
terraform init
terraform fmt -recursive
terraform validate
terraform plan
terraform apply
```

Then return to the repository root, build and load the image into the new cluster, and install three application replicas with Helm:

```bash
cd ../..
docker build -t nk:latest .
minikube image load -p my-work-tf nk:latest
helm upgrade --install nk-app ./helm/nk-app \
  --kube-context my-work-tf \
  --namespace nk-app --create-namespace \
  --set replicaCount=3
kubectl --context=my-work-tf get nodes -o wide
kubectl --context=my-work-tf get pods -n nk-app -o wide
```

Terraform creates the two-node cluster. Helm installs three application replicas. The chart asks Kubernetes Scheduler to balance those Pods across the nodes using a topology-spread preference. See [infra/terraform/README.md](infra/terraform/README.md) for the architecture, details and cleanup steps.

To remove only this separate learning cluster, uninstall its Helm release and run `terraform destroy` from `infra/terraform`. This does not delete your default Minikube profile.

## 7. CI

GitHub Actions checks the website's expected UI elements, builds the Docker image, and runs `helm lint` and `helm template` against the chart.
