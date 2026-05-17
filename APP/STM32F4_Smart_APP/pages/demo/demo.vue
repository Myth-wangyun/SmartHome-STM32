<template>
	<view class="wrapper">
		<view class="header-wrapper">
			<image class="header-wrapper-logo" src="../../static/image/main.png"></image>
		</view>
		<view class="boby-wrapper">
			<view class="data-boby">
				<view class="data">
					<image class="data-logo" src="../../static/image/humi.png"></image>
					<view class="data-text">
						<view class="data-title">湿度</view>
						<view class="data-value">{{humi}}%</view>
					</view>
				</view>
				<view class="data">
					<image class="data-logo" src="../../static/image/temp.png"></image>
					<view class="data-text">
						<view class="data-title">温度</view>
						<view class="data-value">{{temp}}℃</view>
					</view>
				</view>
			</view>
			<view class="data-boby">
				<view class="data">
					<image class="data-logo" src="../../static/image/light.png"></image>
					<view class="data-text">
						<view class="data-title">光照强度</view>
						<view class="data-value">{{light}}lx</view>
					</view>
				</view>
				<view class="data">
					<image class="data-logo" src="../../static/image/human.png"></image>
					<view class="data-text">
						<view class="data-title">人体状态</view>
						<view class="data-value" :style="{ color: human === 0 ? 'green' : 'red' }">
							{{ human === 1 ? '无人' : '有人' }}
						</view>
					</view>
				</view>
			</view>
			<view class="data-boby">
				<view class="data">
					<image class="data-logo" src="../../static/image/window.png"></image>
					<view class="data-text">
						<view class="data-title">窗帘</view>
						<view class="data-value">
							<switch @change="onwindowChange" :checked=window color="#3d7ef9" />
						</view>
					</view>
				</view>
				<view class="data">
					<image class="data-logo" src="../../static/image/fan.png"></image>
					<view class="data-text">
						<view class="data-title">风扇</view>
						<view class="data-value">
							<switch @change="onfanChange" :checked=fan color="#3d7ef9" />
						</view>
					</view>
				</view>
			</view>
			<view class="data-slider">
				<view class="data-show">
					<image class="data-logo" src="../../static/image/LED.png" />
					<view class="slider-container">
						<slider v-model="sliderValue" @change="sliderChange" min="0" max="100" show-value />
					</view>
				</view>
			</view>
		</view>
	</view>
</template>

<script>
	import mqtt from '@/utils/mqtt4.1.0.js';
	export default {
		data() {
			return {
				humi: 0,
				temp: 0,
				light: 0,
				beep: 0,
				window: 0,
				fan: 0,
				sliderValue: 0,
				human: 0,
				time: '12:00', // 默认时间
				serve: {
					host: 'broker.emqx.io', //服务器
					wsport: '8083',
					wssport: '443',
					path: '/mqtt',
				},
				onTopic: 'stm32/smart_G2/pub', //订阅主题
				onSub: 'stm32/smart_G2/sub', //发布主题
				Qos: 2,
				sendMassage: '',
				time: 0,
				receiveMessage: '',
				client: null,
				//MQTT连接的配置
				options: {
					wsOptions: {},
					protocolVersion: 5, //MQTT连接协议版本
					clientId: '',
					keepalive: 60,
					clean: false,
					username: '',
					password: '',
					reconnectPeriod: 1000, //1000毫秒，两次重新连接之间的间隔
					connectTimeout: 30 * 1000, //1000毫秒，两次重新连接之间的间隔
					resubscribe: true //如果连接断开并重新连接，则会再次自动订阅已订阅的主题（默认true）
				},
			};
		},
		onLoad() {
			let that = this;
			console.log(that.options.clientId)
			let clientId = "mqtt_" + Math.random().toString(16).substr(2, 8);

			console.log("生成的随机clientId为：" + clientId);
			that.options.clientId = clientId;
		},
		methods: {
			// 时间选择器变化事件
			bindTimeChange(e) {
				this.time = e.detail.value; // 更新选择的时间
				this.sendTimeToMQTT(this.time); // 发送时间到MQTT
			},
			// 发送时间到MQTT
			sendTimeToMQTT(time) {
				var that = this;
				var message = JSON.stringify({
					"target": "time",
					"value": time
				});
				that.client.publish(that.onSub, message, function(err) {
					if (!err) {
						console.log("成功下发时间命令：" + time);
					}
				});
				// 延时 500ms 后发送第二次
				setTimeout(() => {
					that.client.publish(that.onSub, message, function(err) {
						if (!err) {
							console.log("成功下发时间命令：" + time + "（第二次）");
						}
					});
				}, 500); // 500ms 延时
			},
			sliderChange(e) {
				console.log('value 发生变化：' + e.detail.value)
				var that = this;
				var message = JSON.stringify({
					"target": "lamp",
					"value": e.detail.value
				});
				that.client.publish(that.onSub, message, function(err) {
					if (!err) {
						console.log("成功下发命令——台灯亮度" + e.detail.value);
					}
				});
				// 延时 500ms 后发送第二次
				setTimeout(() => {
					that.client.publish(that.onSub, message, function(err) {
						if (!err) {
							console.log("成功下发命令——台灯亮度" + e.detail.value);
						}
					});
				}, 500); // 500ms 延时
			},
			changeValue(value) {
				var that = this;
				//console.log('传进来的数值：', value);
				var message = JSON.stringify({
					"target": "fan",
					"value": value
				});
				that.client.publish(that.onSub, message, function(err) {
					if (!err) {
						console.log("成功下发命令——风扇速度" + value);
					}
				});
				// 延时 500ms 后发送第二次
				setTimeout(() => {
					that.client.publish(that.onSub, message, function(err) {
						if (!err) {
							console.log("成功下发命令——风扇速度" + value);
						}
					});
				}, 500); // 500ms 延时
			},
			onwindowChange(event) {
				var that = this;
				console.log(event.mp.detail);
				let sw = event.mp.detail.value;
				that.mod = sw;

				// 定义要发送的消息
				const message = sw ? '{"target":"window","value":1}' : '{"target":"window","value":0}';

				// 第一次发送
				that.client.publish(that.onSub, message, function(err) {
					if (!err) {
						console.log("成功下发命令——" + (sw ? "打开窗帘" : "关闭窗帘"));
					}
				});

				// 延时 500ms 后发送第二次
				setTimeout(() => {
					that.client.publish(that.onSub, message, function(err) {
						if (!err) {
							console.log("成功下发命令——" + (sw ? "打开窗帘" : "关闭窗帘") + "（第二次）");
						}
					});
				}, 500); // 500ms 延时
			},
			onfanChange(event) {
				var that = this;
				console.log(event.mp.detail);
				let sw = event.mp.detail.value;
				that.mod = sw;
			
				// 定义要发送的消息
				const message = sw ? '{"target":"fan","value":1}' : '{"target":"fan","value":0}';
			
				// 第一次发送
				that.client.publish(that.onSub, message, function(err) {
					if (!err) {
						console.log("成功下发命令——" + (sw ? "打开窗帘" : "关闭窗帘"));
					}
				});
			
				// 延时 500ms 后发送第二次
				setTimeout(() => {
					that.client.publish(that.onSub, message, function(err) {
						if (!err) {
							console.log("成功下发命令——" + (sw ? "打开窗帘" : "关闭窗帘") + "（第二次）");
						}
					});
				}, 500); // 500ms 延时
			},
			onbeppChange(event) {
				var that = this;
				console.log(event.mp.detail);
				let sw = event.mp.detail.value;
				that.mod = sw;

				// 定义要发送的消息
				const message = sw ? '{"target":"beep","value":1}' : '{"target":"beep","value":0}';

				// 第一次发送
				that.client.publish(that.onSub, message, function(err) {
					if (!err) {
						console.log("成功下发命令——" + (sw ? "打开蜂鸣器" : "关闭蜂鸣器"));
					}
				});

				// 延时 500ms 后发送第二次
				setTimeout(() => {
					that.client.publish(that.onSub, message, function(err) {
						if (!err) {
							console.log("成功下发命令——" + (sw ? "打开蜂鸣器" : "关闭蜂鸣器") + "（第二次）");
						}
					});
				}, 500); // 500ms 延时
			},
			connect: function() {
				var hosts = '',

					// #ifdef APP-PLUS

					hosts = 'wx://' + this.serve.host + ':' + this.serve.wsport + this.serve.path;
				// #endif

				// #ifdef H5

				hosts = 'wss://' + this.serve.host + ':443/mqtt';
				// hosts = 'tcp://49.234.42.125:8083/mqtt';
				// hosts = 'tcp://' + this.globalData.serve.host + ':' + this.globalData.serve.wsport + this.globalData.serve.path;
				//#endif
				// #ifdef MP-WEIXIN
				// wx仅仅可以使用体验版
				hosts = 'wxs://' + this.serve.host + ':443/mqtt';
				//#endif
				console.log(hosts);
				if (this.client == null || this.client.connented == false) {
					uni.showLoading({
						title: '连接中···'
					})
					//console.log(hosts, this.options)
					this.client = mqtt.connect(
						hosts,
						this.options
					);

					this.client.on('connect', () => {
						uni.hideLoading();
						this.showToast('连接成功', 1000, 'success')
						this.subscribe()
					});
					this.client.on('message', (topic, message) => {
						console.log('收到来自' + topic + '的消息' + message.toString());

						let dataFromDev = JSON.parse(message);

						if (dataFromDev.temp !== undefined) {
							this.temp = dataFromDev.temp;
						}
						if (dataFromDev.humi !== undefined) {
							this.humi = dataFromDev.humi;
						}
						if (dataFromDev.lamp !== undefined) {
							this.sliderValue = dataFromDev.lamp;
						}
						if (dataFromDev.light !== undefined) {
							this.light = dataFromDev.light;
						}
						if (dataFromDev.fan !== undefined) {
							this.fan = dataFromDev.fan;
						}
						if (dataFromDev.window !== undefined) {
							this.window = dataFromDev.window;
						}
						if (dataFromDev.beep !== undefined) {
							this.beep = dataFromDev.beep;
						}
						if (dataFromDev.human !== undefined) {
							this.human = dataFromDev.human;
						}
						if (dataFromDev.time !== undefined) {
							this.time = dataFromDev.time; // 更新 time 变量
						}

					});
				}

				this.client.on('reconnect', error => {
					uni.hideLoading();
					this.showToast('正在重连···', 1000)

				});
				this.client.on('error', error => {
					uni.hideLoading();
					this.showToast('连接失败!', 1000)
				});

			},
			subscribe: function() {
				// 判断是否已成功连接
				if (!this.client || !this.client.connected) {
					this.showToast('客户端未连接', 1000)
					return;
				}

				this.client.subscribe(this.onTopic, {
					qos: this.Qos
				}, error => {
					if (!error) {
						this.showToast('订阅成功', 1000, 'success')
						console.log('订阅成功');
					}
				});

				/* //订阅多个主题
			this.client.subscribe(['one', 'two', 'three'], { qos: 1 }, err => {
				console.log(err || '订阅成功');
				this.show(err || '订阅成功');
			 });
			
				    // 订阅不同 qos 的不同主题
				    this.client.subscribe(
				        [
				            { hello: 1 },
				            { 'one/two/three': 2 },
				            { '#': 0 }
				        ],
				        (err) => {
				          this.show();console.log(err || '订阅成功')
				        },
				    )
		
		
			}); */
			},
			publish: function() {
				// 判断是否已成功连接
				if (!this.client || !this.client.connected) {
					this.showToast('客户端未连接', 1000)
					return;
				}
				if (this.sendMassage != '') {
					// var send = '{"code": 200, "msg": "发送打1111指令", "data": "2.doc"}';

					// 定义JSON对象
					const messageq = {
						code: 200,
						msg: '发送打印指令',
						data: '2.doc'
					}

					// 将JSON对象转换为JSON字符串
					const message1 = JSON.stringify(messageq)
					this.client.publish(this.onSub, message1, error => {
						console.log(error || '消息发布成功');
						this.showToast('消息发布成功', 1000, 'success')
					});
				} else {
					this.showToast('发布消息为空', 1000)
				}

			},
			unsubscribe: function() {
				this.client.unsubscribe(
					// topic, topic Array, topic Array-Onject
					// ['one', 'two', 'three'],
					this.onTopic,
					err => {
						console.log(err || '取消订阅成功');
						this.showToast('取消订阅成功', 1000, 'success')
					}
				);
			},
			unconnect: function() {
				if (!this.client || !this.client.connected) {
					this.showToast('客户端未连接', 1000)
					return;
				}
				this.client.end();
				this.client = null
				this.showToast('成功断开连接', 1000, 'success')
				console.log('断开连接');
			},
			showToast: function(title, time, icon = 'none') {
				uni.showToast({
					title: title,
					icon: icon,
				});
				setTimeout(function() {
					uni.hideToast();
				}, time);
			},
		},
		onShow() {

			this.connect();
		},
	}
</script>
<style>
	.wrapper {
		padding: 15px;
	}

	.header-wrapper {
		display: flex;
		height: 200px;
		box-shadow: 0px 0px 7px #d3d3d3;
		margin-top: 20px;
		border-radius: 20px;
		justify-content: center;
	}

	.header-wrapper-logo {
		height: 180px;
		width: 200px;
		margin-top: 20px;
	}

	.data-boby {
		display: flex;
		justify-content: space-between;
	}

	.data {
		display: flex;
		height: 80px;
		width: 160px;
		box-shadow: 0px 0px 7px #d3d3d3;
		margin-top: 20px;
		border-radius: 20px;
		justify-content: space-between;
	}

	.data-logo {
		height: 36px;
		width: 36px;
		margin-top: 20px;
		margin-left: 23px;
	}

	.data-text {
		margin-top: 20px;
		margin-right: 23px;
	}

	.data-value {
		text-align: right;
	}

	.pre {
		background-color: #f5f5f5;
		padding: 10px;
		border-radius: 5px;
		white-space: pre-wrap;
		/* 允许换行 */
		word-wrap: break-word;
		/* 处理长单词换行 */
	}

	.number-box-text {
		margin-top: 15px;
		margin-right: 10px;
		text-align: center;
	}

	.data-slider {
		margin-top: 20px;
		display: flex;
		align-items: center;
	}

	.data-show {
		background-color: #fff;
		width: 100%;
		height: 80px;
		border-radius: 20px;
		display: flex;
		padding: 0 8px;
		box-shadow: #d6d6d6 0px 0px 5px;
		margin-right: 10px;
		margin-left: 5px;
		/* 设置距离屏幕左侧的距离 */
	}

	.slider-container {
		margin-top: 20px;
		flex: 1;
		/* 使用 flex 属性确保 slider-container 占据剩余空间 */
		padding: 0 10px;
		/* 可以根据需要调整 slider-container 内边距 */
	}

	/* 时间选择器容器 */
	.time-picker-container {
		margin-top: 20px;
		padding: 15px;
		background-color: #ffffff;
		border-radius: 15px;
		box-shadow: 0px 0px 10px rgba(0, 0, 0, 0.1);
	}

	/* 时间选择器标题 */
	.uni-title {
		font-size: 16px;
		font-weight: bold;
		color: #333333;
		margin-bottom: 10px;
	}

	/* 时间选择器输入框 */
	.time-picker-input {
		padding: 10px 15px;
		background-color: #f5f5f5;
		border-radius: 10px;
		font-size: 16px;
		color: #333333;
		text-align: center;
		border: 1px solid #e0e0e0;
		cursor: pointer;
	}

	/* 时间选择器输入框悬停效果 */
	.time-picker-input:hover {
		background-color: #e0e0e0;
	}

	/* 时间选择器输入框选中效果 */
	.time-picker-input:active {
		background-color: #d0d0d0;
	}

	/* 列表单元格样式 */
	.uni-list-cell {
		display: flex;
		align-items: center;
		justify-content: space-between;
		padding: 10px 0;
	}

	.uni-list-cell-left {
		font-size: 14px;
		color: #666666;
	}

	.uni-list-cell-db {
		flex: 1;
		margin-left: 15px;
	}
</style>