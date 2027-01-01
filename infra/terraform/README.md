# Terraform: local multi-node Kubernetes infrastructure

This folder uses Terraform to create a **separate Minikube profile** named `my-work-tf` with two Kubernetes nodes using Docker.

It leaves your existing default Minikube profile alone.

## What each tool does

- **Terraform**: creates and deletes the local Minikube cluster infrastructure.
- **Minikube**: runs the Kubernetes nodes as Docker containers on your laptop.
- **Kubernetes**: schedules and manages Pods across those nodes.
- **Helm**: installs and updates the NK website application using the chart in `../../helm/nk-app`.

Terraform does not create cloud servers here. It runs the Minikube CLI locally through Terraform's `terraform_data` resource and local provisioners. This is a learning bridge to infrastructure-as-code; production cloud infrastructure should use the relevant cloud Terraform provider.

## Requirements

- Docker Engine running
- Minikube
- kubectl
- Terraform 1.4+
- Helm
- The project Docker image `nk:latest` built locally

## 1. Create the two-node cluster

From the repository root:

```bash
cd infra/terraform
terraform init
terraform fmt -recursive
terraform validate
terraform plan
terraform apply
```

Review the plan and type `yes` when Terraform asks.

The default configuration requests two nodes, each with 2 CPUs and 2048 MiB memory. This is a modest local learning configuration; actual resource use depends on your laptop and Docker.

## 2. Inspect the nodes

```bash
kubectl --context=my-work-tf get nodes -o wide
kubectl --context=my-work-tf get pods -A -o wide
```

You should see two Kubernetes nodes. The control-plane node can also run application Pods; the second node gives the Scheduler another placement option.

## 3. Build and load the website image

Run from the repository root:

```bash
docker build -t nk:latest .
minikube image load -p my-work-tf nk:latest
```

The image must be loaded into this Minikube profile because the local image is not automatically shared with every Kubernetes node.

## 4. Deploy the app using Helm

Run from the repository root:

```bash
helm lint ./helm/nk-app
helm upgrade --install nk-app ./helm/nk-app \
  --kube-context my-work-tf \
  --namespace nk-app \
  --create-namespace \
  --set replicaCount=3
```

This asks Helm to install the chart with three application replicas. The chart includes a topology-spread preference on the node hostname, so the Scheduler tries to balance matching Pods across the two nodes (for example, two Pods on one node and one on the other). This is a preference, not a guarantee.

Check where the Pods landed:

```bash
kubectl --context=my-work-tf get pods -n nk-app -o wide
kubectl --context=my-work-tf get deployments,services -n nk-app
```

Check the NODE column in the output to see the placement. The chart's topology-spread rule asks Kubernetes to keep the replica counts balanced across eligible nodes. Both nodes still run on the same physical laptop, so this is a learning exercise rather than true hardware high availability.

## 5. Open the website

```bash
minikube service nk-app -p my-work-tf -n nk-app --url
```

Open the URL printed by the command.

## 6. Clean up

Remove the Helm release first:

```bash
helm uninstall nk-app --kube-context my-work-tf -n nk-app
kubectl --context=my-work-tf delete namespace nk-app
```

Then, when you are sure you no longer need this dedicated cluster:

```bash
cd infra/terraform
terraform destroy
```

Terraform destroy deletes only the `my-work-tf` Minikube profile created by this configuration. It does not delete your default Minikube profile.

## Architecture

```text
Your Ubuntu laptop
|
+-- Docker Engine
|   |
|   +-- Minikube profile: my-work-tf
|       |
|       +-- Kubernetes node 1 (control plane)
|       |      +-- NK website Pod(s)
|       |
|       +-- Kubernetes node 2 (worker)
|              +-- NK website Pod(s)
|
+-- Terraform
|      +-- runs minikube start / minikube delete
|
+-- kubectl
|      +-- sends commands to the Kubernetes API
|
+-- Helm
       +-- installs the NK app chart into the cluster
```

**Important:** Terraform creates the cluster; it does not decide which Pod goes on which node. The Kubernetes Scheduler makes Pod placement decisions.
