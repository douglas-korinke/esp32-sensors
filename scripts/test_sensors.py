#!/usr/bin/env python3
"""
Sensor Data Validation Script

This script helps validate and test sensor data from the MQTT broker.
"""

import paho.mqtt.client as mqtt
import json
import time
import argparse
from datetime import datetime
import statistics

class SensorDataValidator:
    def __init__(self, broker, port=1883, username=None, password=None):
        self.broker = broker
        self.port = port
        self.username = username
        self.password = password
        self.client = mqtt.Client("sensor_validator")
        
        # Setup callbacks
        self.client.on_connect = self.on_connect
        self.client.on_message = self.on_message
        
        # Data storage
        self.sensor_data = {}
        self.start_time = None
        self.end_time = None
    
    def on_connect(self, client, userdata, flags, rc):
        """Callback for when the client connects to the broker."""
        print(f"Connected with result code {rc}")
        if rc == 0:
            print("Connection successful")
            # Subscribe to all sensor topics
            client.subscribe("sensors/#")
            print("Subscribed to sensors/#")
        else:
            print(f"Connection failed with code {rc}")
    
    def on_message(self, client, userdata, msg):
        """Callback for when a message is received."""
        try:
            topic = msg.topic
            payload = msg.payload.decode('utf-8')
            
            print(f"Received: {topic} -> {payload}")
            
            # Store the data
            if topic not in self.sensor_data:
                self.sensor_data[topic] = []
            
            # Try to parse as JSON
            try:
                data = json.loads(payload)
                self.sensor_data[topic].append({
                    'timestamp': datetime.now().isoformat(),
                    'data': data
                })
            except json.JSONDecodeError:
                # Store as raw string
                self.sensor_data[topic].append({
                    'timestamp': datetime.now().isoformat(),
                    'data': payload
                })
            
            # Set start time on first message
            if self.start_time is None:
                self.start_time = time.time()
                
        except Exception as e:
            print(f"Error processing message: {e}")
    
    def connect(self):
        """Connect to the MQTT broker."""
        if self.username and self.password:
            self.client.username_pw_set(self.username, self.password)
        
        try:
            self.client.connect(self.broker, self.port, 60)
            self.client.loop_start()
            print(f"Connected to {self.broker}:{self.port}")
        except Exception as e:
            print(f"Connection error: {e}")
            return False
        
        return True
    
    def disconnect(self):
        """Disconnect from the MQTT broker."""
        self.end_time = time.time()
        self.client.loop_stop()
        self.client.disconnect()
        print("Disconnected from broker")
    
    def validate_data(self, topic_filter=None, min_samples=5):
        """Validate collected sensor data."""
        print("\n" + "="*50)
        print("SENSOR DATA VALIDATION REPORT")
        print("="*50)
        
        if not self.sensor_data:
            print("No data collected")
            return
        
        total_messages = sum(len(data) for data in self.sensor_data.values())
        duration = self.end_time - self.start_time if self.end_time and self.start_time else 0
        
        print(f"Total messages received: {total_messages}")
        print(f"Collection duration: {duration:.2f} seconds")
        print(f"Average rate: {total_messages/duration:.2f} msg/sec" if duration > 0 else "N/A")
        print()
        
        for topic, data_points in self.sensor_data.items():
            if topic_filter and topic_filter not in topic:
                continue
                
            print(f"Topic: {topic}")
            print(f"  Messages: {len(data_points)}")
            
            # Analyze numeric data if available
            numeric_values = []
            for point in data_points:
                data = point['data']
                if isinstance(data, dict):
                    # Look for common numeric fields
                    if 'moisture' in data:
                        numeric_values.append(data['moisture'])
                    elif 'level' in data:
                        numeric_values.append(data['level'])
                    elif isinstance(data, (int, float)):
                        numeric_values.append(data)
                elif isinstance(data, (int, float)):
                    try:
                        numeric_values.append(float(data))
                    except ValueError:
                        pass
            
            if numeric_values:
                print(f"  Numeric values: {len(numeric_values)}")
                print(f"    Min: {min(numeric_values):.2f}")
                print(f"    Max: {max(numeric_values):.2f}")
                print(f"    Mean: {statistics.mean(numeric_values):.2f}")
                print(f"    Std Dev: {statistics.stdev(numeric_values):.2f}")
            
            print()
    
    def save_report(self, filename="sensor_report.txt"):
        """Save validation report to file."""
        with open(filename, 'w') as f:
            f.write("SENSOR DATA VALIDATION REPORT\n")
            f.write("="*50 + "\n\n")
            
            if self.sensor_data:
                total_messages = sum(len(data) for data in self.sensor_data.values())
                duration = self.end_time - self.start_time if self.end_time and self.start_time else 0
                
                f.write(f"Total messages received: {total_messages}\n")
                f.write(f"Collection duration: {duration:.2f} seconds\n")
                f.write(f"Average rate: {total_messages/duration:.2f} msg/sec\n\n" if duration > 0 else "N/A\n\n")
                
                for topic, data_points in self.sensor_data.items():
                    f.write(f"Topic: {topic}\n")
                    f.write(f"  Messages: {len(data_points)}\n")
                    
                    # Save sample data
                    if data_points:
                        f.write(f"  Sample data: {data_points[0]}\n")
                    f.write("\n")
        
        print(f"Report saved to {filename}")

def main():
    parser = argparse.ArgumentParser(description="Sensor Data Validation Script")
    parser.add_argument("--broker", default="localhost", help="MQTT broker address")
    parser.add_argument("--port", type=int, default=1883, help="MQTT broker port")
    parser.add_argument("--username", help="MQTT username")
    parser.add_argument("--password", help="MQTT password")
    parser.add_argument("--duration", type=int, default=300, help="Data collection duration in seconds")
    parser.add_argument("--filter", help="Topic filter (e.g., 'rain_barrel')")
    parser.add_argument("--report", help="Save report to file")
    
    args = parser.parse_args()
    
    validator = SensorDataValidator(
        broker=args.broker,
        port=args.port,
        username=args.username,
        password=args.password
    )
    
    print(f"Connecting to {args.broker}:{args.port}...")
    if not validator.connect():
        print("Failed to connect")
        return
    
    try:
        print(f"Collecting data for {args.duration} seconds...")
        time.sleep(args.duration)
    except KeyboardInterrupt:
        print("Stopping data collection...")
    
    validator.disconnect()
    validator.validate_data(topic_filter=args.filter)
    
    if args.report:
        validator.save_report(args.report)

if __name__ == "__main__":
    main()