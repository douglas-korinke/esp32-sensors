#!/usr/bin/env python3
"""
ESP32 Sensors Monorepo Deployment Script

This script helps deploy multiple ESP32 projects via OTA updates.
"""

import subprocess
import sys
import argparse
from pathlib import Path

def run_command(cmd, cwd=None):
    """Run a shell command and return the result."""
    try:
        result = subprocess.run(cmd, shell=True, cwd=cwd, capture_output=True, text=True)
        if result.returncode != 0:
            print(f"Error: {result.stderr}")
            return False
        return True
    except Exception as e:
        print(f"Exception: {e}")
        return False

def get_projects(base_dir):
    """Get list of projects from the projects directory."""
    projects_dir = Path(base_dir) / "projects"
    if not projects_dir.exists():
        print(f"Error: Projects directory not found at {projects_dir}")
        return []
    
    projects = []
    for project_dir in projects_dir.iterdir():
        if project_dir.is_dir():
            projects.append(project_dir.name)
    
    return projects

def build_project(project_name, base_dir):
    """Build a specific project."""
    print(f"Building {project_name}...")
    projects_dir = Path(base_dir) / "projects" / project_name
    
    if not run_command(f"pio run -e {project_name}", cwd=base_dir):
        print(f"Failed to build {project_name}")
        return False
    
    print(f"Successfully built {project_name}")
    return True

def upload_project(project_name, base_dir, ip_address=None):
    """Upload a specific project via OTA."""
    print(f"Uploading {project_name}...")
    
    upload_cmd = f"pio run -e {project_name} -t upload"
    if ip_address:
        upload_cmd += f" --upload-port {ip_address}"
    
    if not run_command(upload_cmd, cwd=base_dir):
        print(f"Failed to upload {project_name}")
        return False
    
    print(f"Successfully uploaded {project_name}")
    return True

def monitor_project(project_name, base_dir):
    """Monitor serial output for a project."""
    print(f"Monitoring {project_name}...")
    print("Press Ctrl+C to stop monitoring")
    
    try:
        run_command(f"pio device monitor -e {project_name}", cwd=base_dir)
    except KeyboardInterrupt:
        print("Monitoring stopped")

def main():
    parser = argparse.ArgumentParser(description="ESP32 Sensors Monorepo Deployment Script")
    parser.add_argument("--build", action="store_true", help="Build all projects")
    parser.add_argument("--upload", action="store_true", help="Upload all projects via OTA")
    parser.add_argument("--monitor", help="Monitor serial output for a specific project")
    parser.add_argument("--project", help="Specify a single project to build/upload")
    parser.add_argument("--ip", help="Specify IP address for OTA upload")
    parser.add_argument("--list", action="store_true", help="List available projects")
    
    args = parser.parse_args()
    
    base_dir = Path(__file__).parent.parent
    
    if args.list:
        projects = get_projects(base_dir)
        print("Available projects:")
        for project in projects:
            print(f"  - {project}")
        return
    
    projects = get_projects(base_dir)
    if not projects:
        print("No projects found")
        return
    
    if args.project:
        if args.project not in projects:
            print(f"Error: Project '{args.project}' not found")
            return
        projects = [args.project]
    
    if args.build:
        for project in projects:
            if not build_project(project, base_dir):
                sys.exit(1)
    
    if args.upload:
        for project in projects:
            if not upload_project(project, base_dir, args.ip):
                sys.exit(1)
    
    if args.monitor:
        if args.monitor not in projects:
            print(f"Error: Project '{args.monitor}' not found")
            return
        monitor_project(args.monitor, base_dir)
    
    if not (args.build or args.upload or args.monitor or args.list):
        parser.print_help()

if __name__ == "__main__":
    main()